#include "practice_tools.hpp"

#include <QApplication>
#include <QBitArray>
#include <QClipboard>
#include <QCloseEvent>
#include <QContextMenuEvent>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QScreen>
#include <QShortcut>
#include <QSlider>
#include <QTextCursor>
#include <QTextDocument>
#include <QVBoxLayout>

namespace quizpane::ui {

void QuestionLabel::setQuestion(const QString& html, const QJsonArray& marks) {
    original_ = html;
    marks_ = marks;
    render();
}

void QuestionLabel::setMarking(bool active) {
    marking_ = active;
    setCursor(active ? Qt::CrossCursor : Qt::IBeamCursor);
    setToolTip(active ? QStringLiteral("拖选文字划线，再选一次取消。右键可清除本题划线。")
                      : QStringLiteral("选中文字后右键划线，或开启底部的划线工具"));
}

void QuestionLabel::mouseReleaseEvent(QMouseEvent* event) {
    QLabel::mouseReleaseEvent(event);
    if (marking_ && event->button() == Qt::LeftButton) toggleSelection();
}

void QuestionLabel::contextMenuEvent(QContextMenuEvent* event) {
    const QString content = text();
    QMenu menu(this);
    auto* toggle = menu.addAction(QStringLiteral("划线 / 取消划线"));
    auto* copy = menu.addAction(QStringLiteral("复制"));
    auto* clear = menu.addAction(QStringLiteral("清除本题划线"));
    toggle->setEnabled(hasSelectedText());
    copy->setEnabled(hasSelectedText());
    clear->setEnabled(!marks_.isEmpty());
    const auto* action = menu.exec(event->globalPos());
    if (content != text()) return;
    if (action == toggle) toggleSelection();
    if (action == copy) QApplication::clipboard()->setText(selectedText());
    if (action == clear) {
        marks_ = {};
        render();
        emit marksChanged(marks_);
    }
}

static QBitArray markedPositions(const QJsonArray& marks, int length) {
    QBitArray marked(length);
    for (const auto& value : marks) {
        const QJsonArray range = value.toArray();
        if (range.size() != 2) continue;
        const int first = range.at(0).toInt(-1), end = range.at(1).toInt(-1);
        if (first >= 0 && first < end && end <= length) marked.fill(true, first, end);
    }
    return marked;
}

void QuestionLabel::toggleSelection() {
    const int first = selectionStart();
    if (first < 0 || selectedText().trimmed().isEmpty()) return;
    const int end = first + static_cast<int>(selectedText().size());
    QTextDocument doc;
    doc.setHtml(original_);
    auto marked = markedPositions(marks_, doc.characterCount() - 1);
    if (end > marked.size()) return;
    bool remove = true;
    for (int i = first; i < end; ++i) if (!marked.testBit(i)) { remove = false; break; }
    marked.fill(!remove, first, end);
    marks_ = {};
    for (int i = 0; i < marked.size();) {
        if (!marked.testBit(i)) { ++i; continue; }
        const int start = i;
        while (i < marked.size() && marked.testBit(i)) ++i;
        marks_.append(QJsonArray{start, i});
    }
    render();
    emit marksChanged(marks_);
}

void QuestionLabel::render() {
    if (marks_.isEmpty()) { setText(original_); return; }
    QTextDocument doc;
    doc.setDefaultFont(font());
    doc.setHtml(original_);
    QTextCursor cursor(&doc);
    QTextCharFormat format;
    format.setFontUnderline(true);
    format.setBackground(QColor(255, 220, 117));
    format.setForeground(QColor(52, 39, 15));
    for (const auto& value : marks_) {
        const QJsonArray range = value.toArray();
        if (range.size() != 2) continue;
        const int first = range.at(0).toInt(-1), end = range.at(1).toInt(-1);
        if (first < 0 || first >= end || end >= doc.characterCount()) continue;
        cursor.setPosition(first);
        cursor.setPosition(end, QTextCursor::KeepAnchor);
        cursor.mergeCharFormat(format);
    }
    // Retain rich text and images, but let the live reading-size stylesheet own the base font.
    const QString html = doc.toHtml();
    const int body = html.indexOf(QStringLiteral("<body"));
    const int start = html.indexOf(QLatin1Char('>'), body) + 1;
    setText(html.mid(start, html.lastIndexOf(QStringLiteral("</body>")) - start));
}

// Strokes use logical pixels so growing the window adds working space without
// stretching handwriting. The transparent ink layer leaves the paper grid intact.
class InkCanvas final : public QWidget {
    Q_OBJECT
public:
    explicit InkCanvas(QWidget* parent) : QWidget(parent) {
        setObjectName(QStringLiteral("scratchCanvas"));
        setMinimumSize(280, 150);
        setCursor(Qt::CrossCursor);
        setAccessibleName(QStringLiteral("草稿纸绘图区"));
    }

    void load(const QJsonArray& strokes) {
        pending_ = {};
        strokes_ = strokes;
        count_ = strokes_.size();
        rebuild();
        emit availabilityChanged(count_ > 0, false);
    }
    void undo() { if (count_ > 0) { --count_; commit(); } }
    void redo() { if (count_ < strokes_.size()) { ++count_; commit(); } }
    void clearPaper() { if (count_ > 0) append(QJsonArray{Clear}); }
    bool erase = false;

signals:
    void changed(const QJsonArray& strokes);
    void availabilityChanged(bool canUndo, bool canRedo);

protected:
    void resizeEvent(QResizeEvent*) override { rebuild(); }
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#fbfaf5"));
        painter.setPen(QColor("#c4cfd1"));
        for (int y = 12; y < height(); y += 20)
            for (int x = 12; x < width(); x += 20) painter.drawPoint(x, y);
        painter.drawImage(0, 0, ink_);
    }
    void mousePressEvent(QMouseEvent* event) override {
        if (event->button() != Qt::LeftButton) return;
        pending_ = {erase ? Eraser : Pen, event->pos().x(), event->pos().y()};
        draw(pending_);
        update();
    }
    void mouseMoveEvent(QMouseEvent* event) override {
        if (pending_.isEmpty()) return;
        extend(event->pos());
    }
    void mouseReleaseEvent(QMouseEvent* event) override {
        if (event->button() != Qt::LeftButton || pending_.isEmpty()) return;
        extend(event->pos());
        finishStroke();
    }
    void hideEvent(QHideEvent*) override { finishStroke(); }

private:
    enum Tool { Pen, Eraser, Clear };
    QImage ink_;
    QJsonArray strokes_, pending_;
    int count_ = 0;

    void extend(QPoint point) {
        const int n = pending_.size();
        const QPoint previous(pending_.at(n - 2).toInt(), pending_.at(n - 1).toInt());
        if (point == previous) return;
        pending_.append(point.x());
        pending_.append(point.y());
        draw({pending_.first(), previous.x(), previous.y(), point.x(), point.y()});
        update(QRect(previous, point).normalized().adjusted(-12, -12, 12, 12));
    }
    void finishStroke() {
        if (pending_.isEmpty()) return;
        const QJsonArray stroke = pending_;
        pending_ = {};
        append(stroke);
    }
    void draw(const QJsonArray& stroke) {
        if (stroke.isEmpty() || ink_.isNull()) return;
        if (stroke.first().toInt() == Clear) { ink_.fill(Qt::transparent); return; }
        if (stroke.size() < 3 || stroke.size() % 2 == 0) return;
        const bool eraser = stroke.first().toInt() == Eraser;
        QPainter painter(&ink_);
        painter.setRenderHint(QPainter::Antialiasing);
        if (eraser) painter.setCompositionMode(QPainter::CompositionMode_Clear);
        painter.setPen(QPen(QColor("#193e65"), eraser ? 18 : 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        QPoint previous(stroke.at(1).toInt(), stroke.at(2).toInt());
        painter.drawPoint(previous);
        for (int i = 3; i + 1 < stroke.size(); i += 2) {
            const QPoint next(stroke.at(i).toInt(), stroke.at(i + 1).toInt());
            painter.drawLine(previous, next);
            previous = next;
        }
    }
    void rebuild() {
        const auto scale = devicePixelRatioF();
        ink_ = QImage(size() * scale, QImage::Format_ARGB32_Premultiplied);
        ink_.setDevicePixelRatio(scale);
        ink_.fill(Qt::transparent);
        for (int i = 0; i < count_; ++i) draw(strokes_.at(i).toArray());
        draw(pending_);
        update();
    }
    void append(const QJsonArray& stroke) {
        while (strokes_.size() > count_) strokes_.removeLast();
        strokes_.append(stroke);
        ++count_;
        commit(stroke.first().toInt() == Clear);
    }
    void commit(bool repaintInk = true) {
        if (repaintInk) rebuild();
        QJsonArray visible;
        for (int i = 0; i < count_; ++i) {
            const auto stroke = strokes_.at(i).toArray();
            if (stroke.size() == 1 && stroke.first().toInt() == Clear) visible = {};
            else visible.append(stroke);
        }
        emit availabilityChanged(count_ > 0, count_ < strokes_.size());
        emit changed(visible);
    }
};

ScratchPad::ScratchPad(QWidget* parent)
    : QWidget(parent, Qt::Tool | Qt::WindowStaysOnTopHint), canvas_(new InkCanvas(this)) {
    setObjectName(QStringLiteral("scratchPad"));
    setAttribute(Qt::WA_QuitOnClose, false);
#ifdef Q_OS_MACOS
    setAttribute(Qt::WA_MacAlwaysShowToolWindow);
#endif
    setStyleSheet(QStringLiteral(
        "QWidget#scratchPad {background:#f1f2ee;}"
        "QWidget#scratchPad QPushButton {color:#314457; background:#ffffff; border:1px solid #d3d8da;"
        "border-radius:5px; padding:4px 8px;}"
        "QWidget#scratchPad QPushButton:hover {background:#e2edf5;}"
        "QWidget#scratchPad QPushButton:checked {background:#244c74; color:white;}"
        "QWidget#scratchPad QPushButton:disabled {color:#9ca7ad;}"
        "QWidget#scratchPad QLabel {color:#485866;}"));
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 6, 6, 6);
    auto* tools = new QHBoxLayout;
    tools->setSpacing(5);
    auto tool = [tools](const QString& text) {
        auto* button = new QPushButton(text);
        tools->addWidget(button);
        return button;
    };
    auto* eraser = tool(QStringLiteral("橡皮"));
    eraser->setCheckable(true);
    connect(eraser, &QPushButton::toggled, canvas_, [this](bool active) { canvas_->erase = active; });
    auto* undo = tool(QStringLiteral("撤销"));
    auto* redo = tool(QStringLiteral("重做"));
    undo->setShortcut(QKeySequence::Undo);
    redo->setShortcut(QKeySequence::Redo);
    connect(undo, &QPushButton::clicked, canvas_, &InkCanvas::undo);
    connect(redo, &QPushButton::clicked, canvas_, &InkCanvas::redo);
    connect(tool(QStringLiteral("清空")), &QPushButton::clicked, canvas_, &InkCanvas::clearPaper);
    connect(canvas_, &InkCanvas::availabilityChanged, this, [undo, redo](bool back, bool forward) {
        undo->setEnabled(back);
        redo->setEnabled(forward);
    });
    tools->addStretch();
    tools->addWidget(new QLabel(QStringLiteral("不透明度")));
    auto* opacity = new QSlider(Qt::Horizontal);
    opacity->setFixedWidth(75);
    opacity->setRange(30, 100);
    opacity->setValue(95);
    opacity->setAccessibleName(QStringLiteral("草稿纸不透明度"));
    setWindowOpacity(0.95);
    connect(opacity, &QSlider::valueChanged, this, [this](int value) { setWindowOpacity(value / 100.0); });
    tools->addWidget(opacity);
    layout->addLayout(tools);
    layout->addWidget(canvas_, 1);
    connect(canvas_, &InkCanvas::changed, this, &ScratchPad::inkChanged);
    connect(new QShortcut(QKeySequence(Qt::Key_Escape), this),
            &QShortcut::activated, this, &QWidget::close);
    resize(420, 310);
}

void ScratchPad::setQuestion(int index, const QJsonArray& ink) {
    setWindowTitle(QStringLiteral("草稿纸 · 第 %1 题").arg(index + 1));
    canvas_->load(ink);
}

void ScratchPad::openBeside(QWidget* anchor) {
    if (!positioned_) {
        const QRect window = anchor->window()->frameGeometry();
        const auto* screen = QGuiApplication::screenAt(window.center());
        if (!screen) screen = QGuiApplication::primaryScreen();
        const QRect area = screen->availableGeometry();
        int x = window.right() + 10;
        if (x + width() > area.right()) x = window.left() - width() - 10;
        move(qMax(area.left(), x), qMax(area.top(), qMin(window.top(), area.bottom() - height())));
        positioned_ = true;
    }
    show();
    raise();
}

void ScratchPad::closeEvent(QCloseEvent* event) {
    emit dismissed();
    QWidget::closeEvent(event);
}

}  // namespace quizpane::ui

#include "practice_tools.moc"
