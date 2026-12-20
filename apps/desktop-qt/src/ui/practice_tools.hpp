#pragma once

#include <QJsonArray>
#include <QLabel>
#include <QWidget>

namespace quizpane::ui {

// Ranges refer to rendered QTextDocument positions, never offsets in raw HTML.
class QuestionLabel final : public QLabel {
    Q_OBJECT
public:
    void setQuestion(const QString& html, const QJsonArray& marks);
    void setMarking(bool active);
    void toggleSelection();
signals:
    void marksChanged(const QJsonArray& marks);
protected:
    void mouseReleaseEvent(QMouseEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;
private:
    void render();
    bool marking_ = false;
    QString original_;
    QJsonArray marks_;
};

class InkCanvas;
class ScratchPad final : public QWidget {
    Q_OBJECT
public:
    explicit ScratchPad(QWidget* parent);
    void setQuestion(int index, const QJsonArray& ink);
    void openBeside(QWidget* anchor);
signals:
    void inkChanged(const QJsonArray& ink);
    void dismissed();
protected:
    void closeEvent(QCloseEvent* event) override;
private:
    InkCanvas* canvas_;
    bool positioned_ = false;
};

}  // namespace quizpane::ui
