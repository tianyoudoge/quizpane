#pragma once

#include <QPushButton>
#include <QStyleOptionButton>
#include <QStylePainter>
#include <QTextLayout>
#include <QtMath>
#include <QLabel>

namespace quizpane::ui {

class ResponsiveOptionImage final : public QLabel {
public:
    explicit ResponsiveOptionImage(const QPixmap& original, QWidget* parent = nullptr)
        : QLabel(parent), original_(original) {
        QSizePolicy policy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        policy.setHeightForWidth(true);
        setSizePolicy(policy);
        setMinimumWidth(0);
        setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    bool hasHeightForWidth() const override { return true; }
    int heightForWidth(int width) const override {
        return original_.isNull() ? 0 : qCeil(qreal(qMin(width, preferredWidth())) *
                                             original_.height() / original_.width());
    }
    QSize sizeHint() const override { return {preferredWidth(), heightForWidth(preferredWidth())}; }
    QSize minimumSizeHint() const override { return {0, 0}; }
protected:
    void resizeEvent(QResizeEvent* event) override {
        QLabel::resizeEvent(event);
        setPixmap(original_.scaledToWidth(qMax(1, qMin(width(), preferredWidth())),
                                          Qt::SmoothTransformation));
    }
private:
    int preferredWidth() const { return qMin(220, original_.width()); }
    QPixmap original_;
};

// Keep native button keyboard/accessibility and exclusive selection semantics,
// but measure and paint the same wrapped text at the actual available width.
class WrappedOptionButton final : public QPushButton {
public:
    explicit WrappedOptionButton(const QString& text, QWidget* parent = nullptr)
        : QPushButton(text, parent) {
        setCheckable(true);
        QSizePolicy policy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        policy.setHeightForWidth(true);
        setSizePolicy(policy);
    }

    bool hasHeightForWidth() const override { return true; }
    int heightForWidth(int width) const override {
        return qCeil(layoutText(qMax(1, width - 4), nullptr)) + 4;
    }
    QSize minimumSizeHint() const override { return {0, fontMetrics().height() + 4}; }
    QSize sizeHint() const override { return {160, heightForWidth(160)}; }

protected:
    void paintEvent(QPaintEvent*) override {
        QStylePainter painter(this);
        QStyleOptionButton option;
        initStyleOption(&option);
        option.text.clear();
        painter.drawControl(QStyle::CE_PushButton, option);
        painter.translate(2, 2);
        layoutText(qMax(1, width() - 4), &painter, &option);
    }
    void changeEvent(QEvent* event) override {
        QPushButton::changeEvent(event);
        if (event->type() == QEvent::FontChange || event->type() == QEvent::StyleChange)
            updateGeometry();
    }

private:
    qreal layoutText(int width, QStylePainter* painter,
                     const QStyleOptionButton* option = nullptr) const {
        QString content = text();
        content.replace(QLatin1Char('\n'), QChar::LineSeparator);
        QTextLayout layout(content, font());
        QTextOption textOption;
        textOption.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        layout.setTextOption(textOption);
        qreal height = 0;
        layout.beginLayout();
        while (true) {
            QTextLine line = layout.createLine();
            if (!line.isValid()) break;
            line.setLineWidth(width);
            line.setPosition(QPointF(0, height));
            height += line.height();
        }
        layout.endLayout();
        if (painter && option) {
            // Let Qt resolve :checked/:disabled foregrounds. A widget's ordinary
            // palette does not include stylesheet pseudo-state text colors.
            for (int index = 0; index < layout.lineCount(); ++index) {
                const QTextLine line = layout.lineAt(index);
                QStyleOptionButton label = *option;
                label.rect = QRect(0, qFloor(line.y()), width, qCeil(line.height()));
                label.text = content.mid(line.textStart(), line.textLength());
                label.text.remove(QChar::LineSeparator);
                // QPushButtonLabel interprets ampersands as mnemonics; options
                // are plain content and must retain literal ampersands.
                label.text.replace(QStringLiteral("&"), QStringLiteral("&&"));
                painter->drawControl(QStyle::CE_PushButtonLabel, label);
            }
        }
        return qMax(height, qreal(fontMetrics().height()));
    }
};

}  // namespace quizpane::ui
