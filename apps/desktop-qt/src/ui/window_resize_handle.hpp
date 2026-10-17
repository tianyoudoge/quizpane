#pragma once

#include <QMouseEvent>
#include <QPainter>
#include <QWindow>
#include <QWidget>

namespace quizpane::ui {

class WindowResizeHandle final : public QWidget {
public:
    explicit WindowResizeHandle(QWidget* parent = nullptr, bool useSystemResize = true)
        : QWidget(parent), useSystemResize_(useSystemResize) {
        setFixedHeight(14);
        setMouseTracking(true);
        setCursor(Qt::SizeVerCursor);
        setToolTip(QStringLiteral("拖动底边调整高度，拖动右下角调整宽度和高度"));
        setAccessibleName(QStringLiteral("调整窗口大小"));
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        QColor color = palette().color(QPalette::WindowText);
        color.setAlpha(110);
        painter.setPen(QPen(color, 2, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(width() / 2 - 14, 7, width() / 2 + 14, 7);
        painter.drawLine(width() - 10, 11, width() - 3, 4);
        painter.drawLine(width() - 5, 11, width() - 3, 9);
    }
    void mousePressEvent(QMouseEvent* event) override {
        if (event->button() != Qt::LeftButton) return;
        diagonal_ = event->pos().x() >= width() - 24;
        const Qt::Edges edges = diagonal_ ? Qt::BottomEdge | Qt::RightEdge : Qt::BottomEdge;
        startPosition_ = globalPosition(event);
        startSize_ = window()->size();
        // macOS and some window managers do not implement startSystemResize.
        manualResize_ = !(useSystemResize_ && window()->windowHandle() &&
                          window()->windowHandle()->startSystemResize(edges));
        event->accept();
    }
    void mouseMoveEvent(QMouseEvent* event) override {
        setCursor(event->pos().x() >= width() - 24 ? Qt::SizeFDiagCursor : Qt::SizeVerCursor);
        if (!manualResize_ || !(event->buttons() & Qt::LeftButton)) return;
        const QPoint delta = globalPosition(event) - startPosition_;
        const QSize minimum = window()->minimumSize().expandedTo(window()->minimumSizeHint());
        window()->resize(qBound(minimum.width(), startSize_.width() + (diagonal_ ? delta.x() : 0),
                                window()->maximumWidth()),
                         qBound(minimum.height(), startSize_.height() + delta.y(),
                                window()->maximumHeight()));
        event->accept();
    }
    void mouseReleaseEvent(QMouseEvent* event) override {
        manualResize_ = false;
        event->accept();
    }

private:
    static QPoint globalPosition(QMouseEvent* event) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        return event->globalPosition().toPoint();
#else
        return event->globalPos();
#endif
    }
    bool useSystemResize_;
    bool manualResize_ = false;
    bool diagonal_ = false;
    QPoint startPosition_;
    QSize startSize_;
};

}  // namespace quizpane::ui
