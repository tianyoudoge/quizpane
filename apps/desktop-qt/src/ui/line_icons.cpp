#include "line_icons.hpp"

#include <QColor>
#include <QIconEngine>
#include <QVariant>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPixmap>
#include <QGuiApplication>

namespace quizpane::ui {

namespace {
class LineIconEngine final : public QIconEngine {
public:
    explicit LineIconEngine(LineIcon type) : type_(type) {}
    QIconEngine* clone() const override { return new LineIconEngine(type_); }
    void paint(QPainter* painter, const QRect& rect, QIcon::Mode mode,
               QIcon::State) override;
    QPixmap pixmap(const QSize& size, QIcon::Mode mode, QIcon::State state) override {
        QPixmap result(size);
        result.fill(Qt::transparent);
        QPainter painter(&result);
        paint(&painter, QRect(QPoint(), size), mode, state);
        return result;
    }
private:
    LineIcon type_;
};

void LineIconEngine::paint(QPainter* target, const QRect& rect, QIcon::Mode mode,
                           QIcon::State) {
    target->save();
    target->translate(rect.topLeft());
    target->scale(rect.width() / 24.0, rect.height() / 24.0);
    QPainter& painter = *target;
    painter.setRenderHint(QPainter::Antialiasing);
    const bool light = QGuiApplication::instance()->property("quizpaneLightTheme").toBool();
    QColor color = light ? QColor(52, 67, 82) : QColor(190, 197, 205, 220);
    if (mode == QIcon::Disabled) color.setAlpha(light ? 100 : 90);
    painter.setPen(QPen(color, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);
    const LineIcon type = type_;
    QPainterPath path;
    switch (type) {
    case LineIcon::Previous:
        path.moveTo(15, 5); path.lineTo(8, 12); path.lineTo(15, 19); path.closeSubpath();
        painter.drawPath(path);
        break;
    case LineIcon::Next:
        path.moveTo(9, 5); path.lineTo(16, 12); path.lineTo(9, 19); path.closeSubpath();
        painter.drawPath(path);
        break;
    case LineIcon::Highlighter:
        path.moveTo(5, 14); path.lineTo(15, 4); path.lineTo(20, 9);
        path.lineTo(10, 19); path.closeSubpath();
        painter.drawPath(path);
        painter.drawLine(8, 11, 13, 16);
        painter.drawLine(6, 16, 3, 19);
        painter.drawLine(3, 21, 20, 21);
        break;
    case LineIcon::ScratchPad:
        painter.drawRoundedRect(QRectF(4, 4, 16, 17), 2, 2);
        painter.drawLine(9, 2, 9, 6);
        painter.drawLine(15, 2, 15, 6);
        path.moveTo(7, 16); path.cubicTo(15, 1, 7, 22, 14, 14);
        path.lineTo(17, 14);
        painter.drawPath(path);
        break;
    case LineIcon::Submit:
        painter.drawRoundedRect(QRectF(3.5, 3.5, 10, 16), 1.5, 1.5);
        painter.drawLine(QPointF(6, 8), QPointF(11, 8));
        painter.drawLine(QPointF(6, 11), QPointF(10, 11));
        path.moveTo(13, 18); path.lineTo(13, 12); path.cubicTo(13, 10, 15, 10, 15, 12);
        path.lineTo(15, 8); path.cubicTo(15, 6.5, 17, 6.5, 17, 8);
        path.lineTo(17, 13); path.lineTo(19, 11); path.cubicTo(20, 10, 21.5, 11.5, 20.5, 13);
        path.lineTo(18, 18); path.closeSubpath();
        painter.drawPath(path);
        break;
    case LineIcon::Save:
        painter.drawRoundedRect(QRectF(4, 3.5, 16, 17), 1.5, 1.5);
        painter.drawRect(QRectF(7, 4.5, 8, 5));
        painter.drawLine(QPointF(8, 17), QPointF(16, 17));
        painter.drawLine(QPointF(8, 13), QPointF(16, 13));
        break;
    case LineIcon::Pin:
        path.moveTo(8, 5); path.lineTo(16, 5); path.lineTo(14, 10);
        path.lineTo(17, 13); path.lineTo(7, 13); path.lineTo(10, 10);
        path.closeSubpath(); painter.drawPath(path);
        painter.drawLine(QPointF(12, 13), QPointF(12, 20));
        break;
    case LineIcon::Resize:
        painter.drawLine(QPointF(5, 10), QPointF(5, 5));
        painter.drawLine(QPointF(5, 5), QPointF(10, 5));
        painter.drawLine(QPointF(19, 14), QPointF(19, 19));
        painter.drawLine(QPointF(19, 19), QPointF(14, 19));
        painter.drawLine(QPointF(8, 8), QPointF(16, 16));
        break;
    case LineIcon::Close:
        painter.drawLine(QPointF(7, 7), QPointF(17, 17));
        painter.drawLine(QPointF(17, 7), QPointF(7, 17));
        break;
    case LineIcon::Catalog:
        for (int y : {6, 12, 18}) {
            painter.drawEllipse(QPointF(6, y), 1, 1);
            painter.drawLine(QPointF(10, y), QPointF(18, y));
        }
        break;
    case LineIcon::QuestionList:
        path.moveTo(5, 3.5); path.lineTo(15, 3.5); path.lineTo(19, 7.5);
        path.lineTo(19, 20.5); path.lineTo(5, 20.5); path.closeSubpath();
        painter.drawPath(path);
        painter.drawLine(QPointF(15, 3.5), QPointF(15, 7.5));
        painter.drawLine(QPointF(15, 7.5), QPointF(19, 7.5));
        for (int y : {10, 14, 18}) {
            painter.drawRect(QRectF(8, y - 1, 2, 2));
            painter.drawLine(QPointF(12, y), QPointF(16, y));
        }
        break;
    case LineIcon::Menu:
        painter.drawLine(QPointF(5, 7), QPointF(19, 7));
        painter.drawLine(QPointF(5, 12), QPointF(19, 12));
        painter.drawLine(QPointF(5, 17), QPointF(19, 17));
        break;
    case LineIcon::ChevronUp:
        path.moveTo(6, 14); path.lineTo(12, 8); path.lineTo(18, 14);
        painter.drawPath(path);
        break;
    case LineIcon::ChevronDown:
        path.moveTo(6, 10); path.lineTo(12, 16); path.lineTo(18, 10);
        painter.drawPath(path);
        break;
    }
    target->restore();
}
}  // namespace

QIcon makeLineIcon(LineIcon type) {
    return QIcon(new LineIconEngine(type));
}

}  // namespace quizpane::ui
