#include "../apps/desktop-qt/src/ui/practice_page_controller.hpp"
#include "../apps/desktop-qt/src/ui/practice_tools.hpp"
#include "quizpane/draft_store.hpp"
#include "quizpane/provider_loader.hpp"
#include "../apps/desktop-qt/src/ui/wrapped_option_button.hpp"
#include "../apps/desktop-qt/src/ui/window_resize_handle.hpp"
#include "../apps/desktop-qt/src/ui/reading_size_popup.hpp"
#include "../apps/desktop-qt/src/app_settings.hpp"

#include <QApplication>
#include <QContextMenuEvent>
#include <QUrl>
#include <QComboBox>
#include <QDialog>
#include <QSpinBox>
#include <QThread>
#include <QVariant>
#include "../apps/desktop-qt/src/ui/line_icons.hpp"
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QTemporaryDir>
#include <QSettings>
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QKeyEvent>
#include <QFontDatabase>

// Exercise both host configurations: a plain page and a page whose course
// status bar already owns the layout, even while that bar is hidden.
bool checkPage(bool withCourseBar, bool withResizeHandle = true, bool multiple = false,
               bool longOptions = true, bool light = false) {
    qApp->setProperty("quizpaneLightTheme", light);
    QWidget window;
    window.setObjectName(QStringLiteral("card"));
    window.setProperty("uiSize", QStringLiteral("small"));
    QFile theme(QFileInfo(QString::fromUtf8(__FILE__)).dir().filePath(light
        ? QStringLiteral("../apps/desktop-qt/resources/desktop-light.qss")
        : QStringLiteral("../apps/desktop-qt/resources/desktop.qss")));
    if (!theme.open(QIODevice::ReadOnly)) return false;
    const QString baseStyle = QString::fromUtf8(theme.readAll());
    window.setStyleSheet(baseStyle);
    auto* root = new QVBoxLayout(&window);
    auto* header = new QWidget;
    auto* pages = new QStackedWidget;
    auto* resizeHandle = new QWidget;
    root->addWidget(header);
    root->addWidget(pages);
    root->addWidget(resizeHandle);
    auto* page = new QWidget;
    pages->addWidget(page);
    auto* catalog = new QWidget;
    pages->addWidget(catalog);
    QVBoxLayout* originalLayout = nullptr;
    QLabel* courseBar = nullptr;
    if (withCourseBar) {
        originalLayout = new QVBoxLayout(page);
        courseBar = new QLabel(QStringLiteral("Course connected"));
        originalLayout->addWidget(courseBar);
        courseBar->hide();
    }
    quizpane::ProviderLoader provider;
    quizpane::DraftStore drafts;
    quizpane::AttemptSession session;
    quizpane::UiSize size = quizpane::UiSize::Small;
    QString providerId;  // No draft writes or external provider requests.
    bool restoreChecked = false;
    quizpane::PracticePageController controller;
    controller.init(page, pages, catalog, header, &window,
                    withResizeHandle ? resizeHandle : nullptr,
                    provider, drafts, session, size, providerId, restoreChecked);
    controller.buildInto();
    header->setFixedHeight(28);
    resizeHandle->setFixedHeight(14);
    controller.controlBar()->setFixedHeight(38);
    if (originalLayout && page->layout() != originalLayout) return false;
    if (!page->isAncestorOf(controller.controlBar()) ||
        page->layout()->indexOf(controller.controlBar()) < 0) return false;
    auto* scroll = page->findChild<QScrollArea*>();
    auto* question = page->findChild<QLabel*>(QStringLiteral("questionText"));
    if (!scroll || !question || page->layout()->indexOf(scroll) < 0) return false;
    if (courseBar && page->layout()->itemAt(0)->widget() != courseBar) return false;

    session.questions = QJsonArray{QJsonObject{
        {"id", "q1"}, {"type", multiple ? "multiple_choice" : "single_choice"}, {"contentHtml", "Test question"},
        {"options", QJsonArray{QJsonObject{
            {"label", "A"}, {"contentHtml", QStringLiteral("长选项不应撑宽窗口。") .repeated(15) +
                QString(140, QLatin1Char('W')) + QStringLiteral("\nA literal &amp; B <br>next line")}}}}}};
    if (!longOptions) {
        QJsonObject shortQuestion = session.questions.first().toObject();
        QJsonArray shortOptions;
        for (const QString& label : {QStringLiteral("A"), QStringLiteral("B"), QStringLiteral("C"), QStringLiteral("D")})
            shortOptions.append(QJsonObject{{"label", label}, {"contentHtml", "short answer"}});
        shortQuestion.insert(QStringLiteral("options"), shortOptions);
        session.questions = QJsonArray{shortQuestion};
    }
    controller.resetForNewQuestions();
    window.resize(400, 500);
    window.show();
    QApplication::processEvents();
    if (!longOptions && !qEnvironmentVariable("QUIZPANE_UI_TEST_SCREENSHOT").isEmpty())
        window.grab().save(qEnvironmentVariable("QUIZPANE_UI_TEST_SCREENSHOT") + QStringLiteral("-short.png"));
    auto* option = page->findChild<QPushButton*>(QStringLiteral("answerOption"));
    if (!question->isVisible() || !option || !option->isVisible() ||
        !controller.controlBar()->isVisible() || scroll->height() <= 0) return false;
    if (!option->hasHeightForWidth()) return false;
    // Narrow layouts and larger fonts must add rows instead of clipping text or
    // widening the scroll content, including tokens without word boundaries.
    for (int pixels : {12, 14, 16, 18, 20, 22, 24}) {
        window.setStyleSheet(baseStyle +
            QStringLiteral("QWidget#card[uiSize] QPushButton#answerOption { font-size: %1px; }").arg(pixels));
        for (int width : {320, 380, 460, 560}) {
            window.resize(width, 600);
            QApplication::processEvents();
            if (window.width() != width || scroll->widget()->width() > scroll->viewport()->width() ||
                option->height() < option->heightForWidth(option->width()) ||
                (longOptions && option->heightForWidth(240) <= option->heightForWidth(480))) return false;
        }
    }
    const QString screenshot = qEnvironmentVariable("QUIZPANE_UI_TEST_SCREENSHOT");
    if (!screenshot.isEmpty() && !withCourseBar) {
        window.resize(320, 600);
        QApplication::processEvents();
        window.grab().save(screenshot + QStringLiteral("-practice-%1-%2.png")
            .arg(light ? QStringLiteral("light") : QStringLiteral("dark"),
                 longOptions ? QStringLiteral("long") : QStringLiteral("short")));
    }
    const QSize userSize = window.size();
    controller.showQuestion(0);
    QApplication::processEvents();
    if (window.size() != userSize) return false;
    option = page->findChild<QPushButton*>(QStringLiteral("answerOption"));
    option->click();
    if (!session.answers.at(0).contains(0)) return false;
    window.setStyleSheet(baseStyle + QStringLiteral(
        "QWidget#card[uiSize] QPushButton#answerOption { font-size: 16px; }"));
    QApplication::processEvents();
    if (!session.answers.at(0).contains(0) || !option->isChecked() || window.size() != userSize) return false;
    if (!screenshot.isEmpty() && !withCourseBar && !longOptions)
        window.grab().save(screenshot + QStringLiteral("-practice-%1-selected.png")
            .arg(light ? QStringLiteral("light") : QStringLiteral("dark")));
    if (!longOptions) {
        const auto buttons = page->findChildren<QPushButton*>(QStringLiteral("answerOption"));
        if (buttons.size() != 4) return false;
        buttons.at(1)->click();
        if (multiple) {
            if (session.answers.at(0) != QSet<int>({0, 1}) || !buttons.at(0)->isChecked()) return false;
            buttons.at(1)->click();
        } else {
            if (session.answers.at(0) != QSet<int>({1}) || buttons.at(0)->isChecked()) return false;
            buttons.at(0)->click();
        }
    }
    if (multiple) {
        option->click();
        if (!session.answers.at(0).isEmpty()) return false;
    }
    if (courseBar) {
        courseBar->show();
        QApplication::processEvents();
        if (!courseBar->isVisible() || !option->isVisible() ||
            !controller.controlBar()->isVisible()) return false;
    }
    return true;
}

static void dragInk(QWidget* target, QPoint start, QPoint end) {
    QMouseEvent press(QEvent::MouseButtonPress, QPointF(start), QPointF(target->mapToGlobal(start)),
                      Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
    QApplication::sendEvent(target, &press);
    QMouseEvent move(QEvent::MouseMove, QPointF(end), QPointF(target->mapToGlobal(end)),
                     Qt::NoButton, Qt::LeftButton, Qt::NoModifier);
    QApplication::sendEvent(target, &move);
    QMouseEvent release(QEvent::MouseButtonRelease, QPointF(end), QPointF(target->mapToGlobal(end)),
                        Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
    QApplication::sendEvent(target, &release);
}

bool checkPracticeTools() {
    auto failed = [](int line) {
        qWarning("Practice tools failure at line %d", line);
        return false;
    };
    using namespace quizpane;
    QTemporaryDir root;
    if (!root.isValid()) return failed(__LINE__);
    qputenv("QUIZPANE_DRAFTS_ROOT", root.path().toUtf8());
    QWidget window;
    auto* layout = new QVBoxLayout(&window);
    auto* header = new QWidget;
    auto* pages = new QStackedWidget;
    layout->addWidget(header);
    layout->addWidget(pages);
    auto* catalog = new QWidget;
    auto* page = new QWidget;
    pages->addWidget(catalog);
    pages->addWidget(page);
    ProviderLoader provider;
    DraftStore drafts;
    AttemptSession session;
    UiSize size = UiSize::Small;
    QString providerId = "tools-test";
    bool checked = false;
    PracticePageController controller;
    controller.init(page, pages, catalog, header, &window, nullptr, provider, drafts,
                    session, size, providerId, checked);
    controller.buildInto();
    QPixmap icon(44, 34);
    icon.fill(Qt::white);
    const QString path = root.filePath("option.png");
    if (!icon.save(path)) return false;
    const QJsonArray options{QJsonObject{{"label","A"},{"contentHtml","ABC"},
                                         {"imageUrl", QUrl::fromLocalFile(path).toString()}},
                             QJsonObject{{"label","B"},{"contentHtml","DEF"}}};
    session.questions = {QJsonObject{{"id","q1"},{"contentHtml","<p>test <u>original</u> &amp; test</p>"},
                                     {"options",options}},
                         QJsonObject{{"id","q2"},{"contentHtml","Other"},{"options",options}}};
    session.attemptId = "tools-attempt";
    window.resize(360, 500);
    window.show();
    controller.resetForNewQuestions();
    QApplication::processEvents();
    auto* stem = page->findChild<ui::QuestionLabel*>();
    auto option = [page] { return page->findChild<QPushButton*>("answerOption"); };
    auto toggle = [&] {
        QContextMenuEvent event(QContextMenuEvent::Mouse, QPoint(5, 5), option()->mapToGlobal(QPoint(5, 5)));
        QApplication::sendEvent(option(), &event);
    };
    if (!stem || !option()) return failed(__LINE__);
    toggle();
    if (!option()->property("excluded").toBool() || !session.answers[0].isEmpty()) return failed(__LINE__);
    toggle();
    if (option()->property("excluded").toBool()) return failed(__LINE__);
    toggle();
    auto* image = page->findChild<QLabel*>("answerOptionImage");
    if (!image || !image->property("excluded").toBool()) return failed(__LINE__);
    auto rightClickImage = [&] {
        QContextMenuEvent context(QContextMenuEvent::Mouse, image->geometry().center(),
                                  image->mapToGlobal(image->rect().center()));
        QApplication::sendEvent(image->parentWidget(), &context);
    };
    rightClickImage();
    if (option()->property("excluded").toBool() || image->property("excluded").toBool()) return failed(__LINE__);
    rightClickImage();
    const QString original = stem->text();
    stem->setSelection(0, 4);
    stem->toggleSelection();
    if (!stem->text().contains("#ffdc75") || !stem->text().contains("original")) return failed(__LINE__);
    stem->setSelection(0, 4);
    stem->toggleSelection();
    if (stem->text() != original) return failed(__LINE__);
    // Select the second occurrence after an entity, remove the middle of that
    // mark, then redraw it. No changes should leak into the source HTML.
    stem->setSelection(16, 4);
    if (stem->selectedText() != "test") return failed(__LINE__);
    stem->toggleSelection();
    stem->setSelection(17, 2);
    stem->toggleSelection();
    stem->setSelection(16, 4);
    stem->toggleSelection();
    stem->setSelection(16, 4);
    stem->toggleSelection();
    if (stem->text() != original) return failed(__LINE__);
    QPushButton* paper = nullptr;
    QPushButton* mark = nullptr;
    for (auto* b : page->findChildren<QPushButton*>()) {
        if (b->accessibleName() == QStringLiteral("草稿纸")) paper = b;
        if (b->accessibleName() == QStringLiteral("题干划线")) mark = b;
    }
    if (!paper || !mark) return failed(__LINE__);
    mark->click();
    dragInk(stem, QPoint(1, stem->height()/2), QPoint(24, stem->height()/2));
    if (!stem->text().contains("#ffdc75")) return failed(__LINE__);
    auto pressF2 = [](QWidget* target) {
        target->activateWindow();
        QApplication::processEvents();
        QKeyEvent press(QEvent::KeyPress, Qt::Key_F2, Qt::NoModifier);
        QApplication::sendEvent(target, &press);
        QApplication::processEvents();
    };
    pressF2(&window);
    auto* pad = window.findChild<ui::ScratchPad*>();
    if (!pad || !pad->isVisible()) return failed(__LINE__);
    pressF2(pad);
    if (pad->isVisible() || paper->isChecked()) return failed(__LINE__);
    paper->click();
    QApplication::processEvents();
    auto* canvas = pad->findChild<QWidget*>("scratchCanvas");
    if (!canvas) return failed(__LINE__);
    auto inkAt = [canvas](int x) {
        const auto image = canvas->grab().toImage();
        return image.pixelColor(QPoint(x, 24) * image.devicePixelRatio()).red() < 100;
    };
    auto tool = [pad](const QString& caption) {
        for (auto* button : pad->findChildren<QPushButton*>())
            if (button->text() == caption) { button->click(); return; }
    };
    dragInk(canvas, {12, 24}, {120, 24});
    if (!inkAt(40)) return failed(__LINE__);
    tool(QStringLiteral("橡皮"));
    dragInk(canvas, {40, 10}, {40, 40});
    if (inkAt(40) || !inkAt(80)) return failed(__LINE__);
    tool(QStringLiteral("撤销"));
    if (!inkAt(40)) return failed(__LINE__);
    tool(QStringLiteral("重做"));
    if (inkAt(40)) return failed(__LINE__);
    tool(QStringLiteral("清空"));
    if (inkAt(80)) return failed(__LINE__);
    tool(QStringLiteral("撤销"));
    if (!inkAt(80)) return failed(__LINE__);
    controller.showQuestion(1);
    if (inkAt(80) || option()->property("excluded").toBool() || stem->text().contains("#ffdc75")) return failed(__LINE__);
    controller.showQuestion(0);
    window.hide();
    if (pad->isVisible()) return failed(__LINE__);
    window.show();
    QApplication::processEvents();
    if (!pad->isVisible() || !inkAt(80) || inkAt(40)) return failed(__LINE__);
    controller.saveDraft();
    DraftSnapshot saved;
    if (!drafts.load(providerId, &saved) || saved.annotations.size() != 1 ||
        saved.annotations["0"].toObject()["ink"].toArray().size() != 2 ||
        saved.questions != session.questions) return failed(__LINE__);
    controller.finishAttempt();
    if (pad->isVisible()) return failed(__LINE__);
    controller.resetForNewQuestions();
    if (stem->text() != original || inkAt(80) || option()->property("excluded").toBool()) return failed(__LINE__);
    // Reload persisted marks after clearing in-memory state.
    controller.finishAttempt();
    if (!drafts.save(saved)) return failed(__LINE__);
    QTimer::singleShot(0, [] {
        auto* dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
        if (!dialog) return;
        for (auto* button : dialog->findChildren<QPushButton*>())
            if (button->text() == QStringLiteral("继续练习")) { button->click(); return; }
        dialog->reject();
    });
    if (!controller.maybeRestoreDraft() || !stem->text().contains("#ffdc75") ||
        !option()->property("excluded").toBool() || !inkAt(80)) return failed(__LINE__);
    controller.activateOption(0);
    if (!option()->isChecked() || option()->property("excluded").toBool() ||
        !session.answers[0].contains(0)) return failed(__LINE__);
    controller.activateOption(1);
    image = page->findChild<QLabel*>("answerOptionImage");
    const auto point = image->geometry().center();
    dragInk(image->parentWidget(), point, point);
    if (!option()->isChecked() || !session.answers[0].contains(0)) return failed(__LINE__);
    toggle();
    if (!option()->isChecked() || option()->property("excluded").toBool()) return failed(__LINE__);
    const auto payload = controller.answerPayload().first().toObject();
    return !payload.contains("annotations") && !payload.contains("ink") &&
           payload.value("answer").toObject().value("choice") == QStringLiteral("0");
}

bool checkTiming() {
    using namespace quizpane;
    const QJsonArray questions{
        QJsonObject{{"id","a"}, {"sourceSectionTitle","Math"}, {"type","multiple_choice"}},
        QJsonObject{{"id","b"}, {"sourceSectionTitle","Logic"}},
        QJsonObject{{"id","c"}, {"sourceSectionTitle","Math"}},
        QJsonObject{{"id","d"}}};
    AttemptTiming timing;
    timing.reset(questions, "General", {900, 8000, 400, 0});
    timing.add(0, 300);
    if (timing.totalMs != 9600 || timing.moduleMs.value("Math") != 1600 ||
        timing.modules.last() != "General" || AttemptTiming::format(3601000) != "1:00:01") return false;
    timing.assignModule(1, 2, "New");
    if (timing.moduleMs.value("New") != 8400 || timing.moduleMs.value("Math") != 1200 ||
        timing.totalMs != 9600) return false;

    QTemporaryDir root;
    if (!root.isValid()) return false;
    qputenv("QUIZPANE_DRAFTS_ROOT", root.path().toUtf8());
    QWidget window;
    auto* layout = new QVBoxLayout(&window);
    auto* header = new QWidget;
    auto* pages = new QStackedWidget;
    layout->addWidget(header);
    layout->addWidget(pages);
    auto* catalog = new QWidget;
    auto* page = new QWidget;
    pages->addWidget(catalog);
    pages->addWidget(page);
    ProviderLoader provider;
    DraftStore drafts;
    AttemptSession session;
    UiSize size = UiSize::Small;
    QString providerId = "timing-tests";
    bool checked = false;
    PracticePageController controller;
    controller.init(page, pages, catalog, header, &window, nullptr, provider, drafts,
                    session, size, providerId, checked);
    controller.buildInto();
    session.questions = questions;
    session.attemptId = "attempt";
    window.show();
    controller.resetForNewQuestions();
    QApplication::processEvents();
    session.timing.add(0, 2000);
    session.answers[0] = {0, 2};
    controller.showQuestion(1);
    const auto first = session.timing.questionMs[0];
    bool timeVisible = false;
    for (auto* label : page->findChildren<QLabel*>())
        if (label->accessibleName() == QStringLiteral("答题用时"))
            timeVisible = label->isVisible() && label->text().contains("Logic");
    if (!timeVisible) return false;
    if (controller.answerPayload().first().toObject().value("time").toInt() != first / 1000) return false;
    QThread::msleep(20);
    window.hide();
    const auto second = session.timing.questionMs[1];
    if (second <= 0) return false;
    auto staysPaused = [&]() {
        const auto before = session.timing.totalMs;
        QThread::msleep(20);
        controller.answerPayload();
        return before == session.timing.totalMs;
    };
    if (!staysPaused()) return false;
    window.show();
    QApplication::processEvents();
    QThread::msleep(20);
    window.showMinimized();
    QApplication::processEvents();
    if (!staysPaused()) return false;
    window.showNormal();
    QApplication::processEvents();
    controller.showQuestion(0);
    if (session.timing.questionMs[1] <= second) return false;
    QThread::msleep(20);
    pages->setCurrentWidget(catalog);
    if (!staysPaused() || session.timing.questionMs[0] <= first) return false;
    pages->setCurrentWidget(page);
    controller.submitAttempt();
    if (!staysPaused()) return false;
    controller.hideSubmitConfirmation();
    QPushButton* edit = nullptr;
    for (auto* button : page->findChildren<QPushButton*>())
        if (button->text() == QStringLiteral("划分模块")) edit = button;
    if (!edit) return false;
    QTimer::singleShot(0, [] {
        auto* dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
        if (!dialog) return;
        dialog->findChild<QComboBox*>()->setEditText("Combined");
        dialog->findChildren<QSpinBox*>().last()->setValue(2);
        dialog->accept();
    });
    edit->click();
    if (session.timing.modules.value(1) != "Combined" ||
        session.timing.moduleMs.value("Combined") != session.timing.totalMs) return false;
    pages->setCurrentWidget(catalog);
    const auto saved = session.timing.totalMs;
    controller.finishAttempt();
    session = {};
    QTimer::singleShot(0, [] {
        auto* dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
        if (!dialog) return;
        for (auto* button : dialog->findChildren<QPushButton*>())
            if (button->text() == QStringLiteral("继续练习")) { button->click(); return; }
        dialog->reject();
    });
    if (!controller.maybeRestoreDraft() || session.timing.totalMs != saved ||
        session.timing.modules.value(1) != "Combined" || session.answers.value(0) != QSet<int>{0, 2}) return false;
    controller.finishAttempt();
    if (!staysPaused()) return false;
    controller.resetForNewQuestions();
    return session.timing.totalMs == 0 && session.timing.modules.value(0) == "Math";
}

bool checkResizeFallback() {
    QWidget window;
    window.setMinimumSize(320, 240);
    window.resize(400, 400);
    quizpane::ui::WindowResizeHandle handle(&window, false);
    handle.resize(380, 14);
    window.show();
    QApplication::processEvents();
    auto drag = [&handle](QPoint local, QPoint delta) {
        const QPoint global = handle.mapToGlobal(local);
        QMouseEvent press(QEvent::MouseButtonPress, QPointF(local), QPointF(global),
                          Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(&handle, &press);
        QMouseEvent move(QEvent::MouseMove, QPointF(local + delta), QPointF(global + delta),
                         Qt::NoButton, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(&handle, &move);
        QMouseEvent release(QEvent::MouseButtonRelease, QPointF(local + delta), QPointF(global + delta),
                            Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
        QApplication::sendEvent(&handle, &release);
    };
    const QPoint origin = window.pos();
    drag(QPoint(100, 7), QPoint(80, 60));
    if (window.size() != QSize(400, 460) || window.pos() != origin) return false;
    drag(QPoint(378, 7), QPoint(80, 60));
    if (window.size() != QSize(480, 520)) return false;
    drag(QPoint(378, 7), QPoint(-1000, -1000));
    return window.size() == QSize(320, 240);
}

bool checkReadingSizePopup() {
    for (bool light : {false, true}) {
        QWidget host;
        host.resize(380, 560);
        QLabel reading(QStringLiteral("Actual question"), &host);
        host.show();
        int changes = 0;
        quizpane::ui::ReadingSizePopup popup(22, 12, light, [&](int pixels) {
            ++changes;
            quizpane::AppSettings::setReadingFontSize(pixels);
            reading.setStyleSheet(QStringLiteral("font-size: %1px;").arg(pixels == 0 ? 12 : pixels));
        }, &host);
        popup.show();
        QApplication::processEvents();
        const QSize hostSize = host.size();
        const QSize popupSize = popup.size();
        auto* slider = popup.findChild<QSlider*>(QStringLiteral("readingSizeSlider"));
        auto* preview = popup.findChild<QLabel*>(QStringLiteral("readingSizePreview"));
        auto* description = popup.findChild<QLabel*>(QStringLiteral("readingSizeDescription"));
        auto* smaller = popup.findChild<QPushButton*>(QStringLiteral("readingSizeSmaller"));
        auto* larger = popup.findChild<QPushButton*>(QStringLiteral("readingSizeLarger"));
        if (!slider || !preview || !description || !smaller || !larger ||
            slider->value() != 5 || preview->font().pixelSize() != 22 || changes != 0) return false;
        larger->click();
        QApplication::processEvents();
        if (!popup.isVisible() || larger->isEnabled() || reading.font().pixelSize() != 24 ||
            preview->font().pixelSize() != 24 || quizpane::AppSettings::readingFontSize() != 24 ||
            popup.size() != popupSize || host.size() != hostSize) return false;
        const QString screenshot = qEnvironmentVariable("QUIZPANE_UI_TEST_SCREENSHOT");
        if (!screenshot.isEmpty())
            popup.grab().save(screenshot + (light ? QStringLiteral("-reading-light.png")
                                                  : QStringLiteral("-reading-dark.png")));
        smaller->click();
        if (quizpane::AppSettings::readingFontSize() != 22) return false;
        slider->setValue(0);
        if (smaller->isEnabled() || reading.font().pixelSize() != 12) return false;
        popup.findChild<QPushButton*>(QStringLiteral("resetReadingSize"))->click();
        QApplication::processEvents();
        if (quizpane::AppSettings::readingFontSize() != 0 || description->text() != QStringLiteral("默认") ||
            preview->font().pixelSize() != 12 || reading.font().pixelSize() != 12 ||
            host.size() != hostSize || !popup.isVisible()) return false;
        popup.findChild<QPushButton*>(QStringLiteral("readingSizeDone"))->click();
        if (popup.isVisible()) return false;
        popup.show();
        QKeyEvent right(QEvent::KeyPress, Qt::Key_Right, Qt::NoModifier);
        QApplication::sendEvent(slider, &right);
        if (quizpane::AppSettings::readingFontSize() != 14 || !popup.isVisible()) return false;
        QKeyEvent escape(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
        QApplication::sendEvent(&popup, &escape);
        if (popup.isVisible()) return false;
    }
    return true;
}

bool checkSelectedOptionColor() {
    quizpane::ui::WrappedOptionButton button(QStringLiteral("A. selected & readable"));
    button.setStyleSheet(QStringLiteral(
        "QPushButton { color: #304050; background: transparent; border: none; padding: 0; text-align: left; }"
        "QPushButton:checked { color: #ff00ff; }"));
    button.resize(260, button.heightForWidth(260));
    button.show();
    QApplication::processEvents();
    const auto magentaPixels = [&button] {
        const QImage image = button.grab().toImage();
        int count = 0;
        for (int y = 0; y < image.height(); ++y)
            for (int x = 0; x < image.width(); ++x) {
                const QColor pixel = image.pixelColor(x, y);
                if (pixel.red() > 220 && pixel.blue() > 220 && pixel.green() < 60) ++count;
            }
        return count;
    };
    if (magentaPixels() != 0) return false;
    button.setChecked(true);
    QApplication::processEvents();
    return magentaPixels() > 10;
}

int main(int argc, char** argv) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
#ifdef Q_OS_WIN
    // Windows offscreen uses FreeType and does not discover native fonts.
    // Pixel assertions need a real font, just like solution_page_controller_test.
    const int fontId = QFontDatabase::addApplicationFont(
        QDir(qEnvironmentVariable("WINDIR", QStringLiteral("C:/Windows")))
            .filePath(QStringLiteral("Fonts/arial.ttf")));
    const QStringList families = QFontDatabase::applicationFontFamilies(fontId);
    if (fontId < 0 || families.isEmpty()) return 17;
    app.setFont(QFont(families.first()));
#endif
    QTemporaryDir settingsDirectory;
    app.setOrganizationName(QStringLiteral("QuizPaneUiTests"));
    app.setApplicationName(QStringLiteral("PracticeLayout"));
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, settingsDirectory.path());
    QSettings().setValue(QStringLiteral("practice/autoAdvanceMs"), 0);
    quizpane::AppSettings::setReadingFontSize(18);
    if (quizpane::AppSettings::readingFontSize() != 18) return 5;
    QSettings().sync();
    if (QSettings().value(QStringLiteral("ui/readingFontSize")).toInt() != 18) return 6;
    quizpane::AppSettings::setReadingFontSize(100);
    if (quizpane::AppSettings::readingFontSize() != 24) return 7;
    quizpane::AppSettings::setReadingFontSize(0);
    if (quizpane::AppSettings::readingFontSize() != 0) return 8;
    if (!checkPracticeTools()) return 23;
    if (!checkTiming()) return 22;
    if (!checkResizeFallback()) return 9;
    if (!checkReadingSizePopup()) return 13;
    if (!checkSelectedOptionColor()) return 16;
    // The same icon must repaint with the new theme, including disabled state.
    const QIcon icon = quizpane::ui::makeLineIcon(quizpane::ui::LineIcon::Menu);
    app.setProperty("quizpaneLightTheme", false);
    const QImage dark = icon.pixmap(24, 24).toImage();
    app.setProperty("quizpaneLightTheme", true);
    const QImage light = icon.pixmap(24, 24).toImage();
    const QImage disabled = icon.pixmap(24, 24, QIcon::Disabled).toImage();
    const QColor darkPixel = dark.pixelColor(12, 7);
    const QColor lightPixel = light.pixelColor(12, 7);
    if (darkPixel.alpha() < 100 || darkPixel.red() < 150 ||
        lightPixel.alpha() < 150 || lightPixel.red() > 80 ||
        disabled.pixelColor(12, 7).alpha() >= lightPixel.alpha()) return 4;
    app.setProperty("quizpaneLightTheme", false);
    if (!checkPage(false)) return 1;
    if (!checkPage(true)) return 2;
    if (!checkPage(true, false)) return 3;
    if (!checkPage(false, true, true)) return 10;
    if (!checkPage(false, true, false, false)) return 12;
    if (!checkPage(false, true, false, true, true)) return 14;
    if (!checkPage(false, true, true, false, true)) return 15;
    QPixmap original(800, 400);
    original.fill(Qt::green);
    quizpane::ui::ResponsiveOptionImage image(original);
    image.resize(100, 50);
    image.show();
    QApplication::processEvents();
    if (image.minimumSizeHint().width() != 0 || image.heightForWidth(100) != 50 ||
        image.heightForWidth(500) != 110) return 11;
    return 0;
}
