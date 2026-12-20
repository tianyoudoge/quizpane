#include "practice_page_controller.hpp"
#include "practice_tools.hpp"
#include "wrapped_option_button.hpp"

#include "../app_settings.hpp"
#include "app_dialogs.hpp"
#include "line_icons.hpp"
#include "material_card.hpp"
#include "question_navigator.hpp"
#include "formula_formatter.hpp"
#include "quizpane/draft_store.hpp"
#include "quizpane/pending_call.hpp"
#include "quizpane/provider_loader.hpp"
#include "quizpane/provider_response_router.hpp"

#include <QApplication>
#include <QButtonGroup>
#include <QShortcut>
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QEvent>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QFrame>
#include <QGraphicsOpacityEffect>
#include <QToolTip>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QScreen>
#include <QScrollArea>
#include <QScrollBar>
#include <QStackedWidget>
#include <QStyle>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>

#include <algorithm>

namespace quizpane {
namespace {

using ui::LineIcon;
using ui::makeLineIcon;

QString plainText(const QString& html) {
    // 选项文本只是 paragraph() 生成的简单 <p>/<span>/<br> 包裹 + toHtmlEscaped()
    // 转义，不需要 QTextDocument 的完整 HTML 解析和排版树构建——那是翻题时最重的
    // 单步开销，在 Win7 低配机上尤其明显。手动去标签 + 反转义即可等价还原纯文本。
    static const QRegularExpression tagPattern(QStringLiteral("<[^>]*>"));
    QString text = html;
    text.replace(QStringLiteral("<br>"), QStringLiteral("\n"), Qt::CaseInsensitive);
    text.remove(tagPattern);
    text.replace(QStringLiteral("&nbsp;"), QStringLiteral(" "));
    text.replace(QStringLiteral("&lt;"), QStringLiteral("<"));
    text.replace(QStringLiteral("&gt;"), QStringLiteral(">"));
    text.replace(QStringLiteral("&quot;"), QStringLiteral("\""));
    text.replace(QStringLiteral("&#39;"), QStringLiteral("'"));
    text.replace(QStringLiteral("&amp;"), QStringLiteral("&"));
    return text.trimmed();
}

int countAnswered(const QVector<QSet<int>>& answers) {
    return static_cast<int>(std::count_if(answers.cbegin(), answers.cend(),
        [](const QSet<int>& choices) { return !choices.isEmpty(); }));
}

void clearLayout(QLayout* layout) {
    while (layout && layout->count() > 0) {
        QLayoutItem* item = layout->takeAt(0);
        if (item->layout()) clearLayout(item->layout());
        delete item->widget();
        delete item;
    }
}

}  // namespace

void PracticePageController::init(
    QWidget* practicePage, QStackedWidget* pages, QWidget* catalogPage, QWidget* headerBar,
    QWidget* card, QWidget* resizeHandle, ProviderLoader& provider, DraftStore& draftStore,
    AttemptSession& session, UiSize& uiSize, QString& providerId, bool& draftRestoreChecked) {
    practicePage_ = practicePage; pages_ = pages; catalogPage_ = catalogPage;
    headerBar_ = headerBar; card_ = card; resizeHandle_ = resizeHandle; provider_ = &provider;
    draftStore_ = &draftStore; session_ = &session; uiSize_ = &uiSize; providerId_ = &providerId;
    draftRestoreChecked_ = &draftRestoreChecked;
}

void PracticePageController::buildInto() {
    // MainWindow may already have installed the course status bar in this layout.
    // Append the practice controls to it so every widget belongs to the same page.
    auto* practiceLayout = qobject_cast<QVBoxLayout*>(practicePage_->layout());
    if (!practiceLayout) practiceLayout = new QVBoxLayout(practicePage_);
    practiceLayout->setContentsMargins(0, 14, 0, 0);
    practiceLayout->setSpacing(10);
    practiceTitleLabel_ = new QLabel;
    practiceTitleLabel_->setObjectName(QStringLiteral("pageTitle"));
    practiceTitleLabel_->setWordWrap(true);
    practiceTitleLabel_->setVisible(false);
    practiceProgressLabel_ = new QLabel;
    practiceProgressLabel_->setObjectName(QStringLiteral("detail"));
    questionScroll_ = new QScrollArea;
    questionScroll_->setWidgetResizable(true);
    questionScroll_->setFrameShape(QFrame::NoFrame);
    questionScroll_->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    questionScroll_->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    questionContent_ = new QWidget;
    questionContentLayout_ = new QVBoxLayout(questionContent_);
    questionContentLayout_->setContentsMargins(0, 4, 4, 4);
    practiceMaterialCard_ = new ui::MaterialCard;
    questionLabel_ = new ui::QuestionLabel;
    questionLabel_->setMarking(false);
    annotationSave_.setSingleShot(true);
    annotationSave_.setInterval(350);
    QObject::connect(&annotationSave_, &QTimer::timeout, this, &PracticePageController::saveDraft);
    QObject::connect(questionLabel_, &ui::QuestionLabel::marksChanged, this,
        [this](const QJsonArray& marks) { setAnnotation(QStringLiteral("marks"), marks); });
    questionLabel_->setObjectName(QStringLiteral("questionText"));
    questionLabel_->setWordWrap(true);
    questionLabel_->setTextFormat(Qt::RichText);
    questionLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    optionsLayout_ = new QVBoxLayout;
    optionsLayout_->setSpacing(8);
    questionContentLayout_->addWidget(practiceMaterialCard_);
    questionContentLayout_->addWidget(questionLabel_);
    questionContentLayout_->addSpacing(10);
    questionContentLayout_->addLayout(optionsLayout_);
    questionContentLayout_->addStretch();
    questionScroll_->setWidget(questionContent_);
    practiceControlBar_ = new QWidget;
    practiceControlBar_->setObjectName(QStringLiteral("controlBar"));
    auto* questionNav = new QHBoxLayout(practiceControlBar_);
    questionNav->setContentsMargins(0, 0, 0, 0);
    previousQuestionButton_ = new QPushButton;
    nextQuestionButton_ = new QPushButton;
    questionListButton_ = new QPushButton;
    submitButton_ = new QPushButton;
    previousQuestionButton_->setIcon(makeLineIcon(LineIcon::Previous));
    nextQuestionButton_->setIcon(makeLineIcon(LineIcon::Next));
    questionListButton_->setIcon(makeLineIcon(LineIcon::QuestionList));
    submitButton_->setIcon(makeLineIcon(LineIcon::Submit));
    for (auto* button : {previousQuestionButton_, nextQuestionButton_, questionListButton_, submitButton_})
        button->setObjectName(QStringLiteral("navIconButton"));
    previousQuestionButton_->setAccessibleName(QStringLiteral("上一题"));
    previousQuestionButton_->setToolTip(QStringLiteral("上一题"));
    nextQuestionButton_->setAccessibleName(QStringLiteral("下一题"));
    nextQuestionButton_->setToolTip(QStringLiteral("下一题"));
    questionListButton_->setAccessibleName(QStringLiteral("选题清单"));
    questionListButton_->setToolTip(QStringLiteral("选题清单"));
    submitButton_->setAccessibleName(QStringLiteral("交卷"));
    submitButton_->setToolTip(QStringLiteral("交卷"));
    questionNav->addWidget(previousQuestionButton_);
    questionNav->addWidget(nextQuestionButton_);
    questionNav->addWidget(questionListButton_);
    questionNav->setSpacing(6);
    questionNav->addStretch();
    auto tool = [questionNav](LineIcon icon, const QString& name, const QString& hint) {
        auto* button = new QPushButton;
        button->setObjectName(QStringLiteral("navIconButton"));
        button->setAccessibleName(name);
        button->setToolTip(hint);
        button->setIcon(makeLineIcon(icon));
        button->setCheckable(true);
        button->setEnabled(false);
        button->setStyleSheet(QStringLiteral(
            "QPushButton#navIconButton:checked { background:rgba(83,151,210,65); border-radius:6px; }"));
        questionNav->addWidget(button);
        return button;
    };
    markButton_ = tool(LineIcon::Highlighter, QStringLiteral("题干划线"),
        QStringLiteral("开启后拖选题干划线，再选一次取消"));
    paperButton_ = tool(LineIcon::ScratchPad, QStringLiteral("草稿纸"), QStringLiteral("显示或收起草稿纸 (F2)"));
    auto* paperShortcut = new QShortcut(QKeySequence(Qt::Key_F2), practicePage_);
    paperShortcut->setContext(Qt::ApplicationShortcut);
    paperShortcut->setAutoRepeat(false);
    QObject::connect(paperShortcut, &QShortcut::activated, this, [this] {
        auto* active = QApplication::activeWindow();
        if (active == practicePage_->window() || (scratchPad_ && active == scratchPad_))
            paperButton_->click();
    });
    QObject::connect(markButton_, &QPushButton::toggled, questionLabel_, &ui::QuestionLabel::setMarking);
    QObject::connect(markButton_, &QPushButton::clicked, &autoAdvance_, &QTimer::stop);
    QObject::connect(paperButton_, &QPushButton::clicked, &autoAdvance_, &QTimer::stop);
    QObject::connect(paperButton_, &QPushButton::toggled, this, &PracticePageController::syncScratchPad);
    questionNav->addStretch();
    questionNav->addWidget(submitButton_);
    QObject::connect(previousQuestionButton_, &QPushButton::clicked, practicePage_,
            [this] { showQuestion(currentQuestionIndex_ - 1); });
    QObject::connect(nextQuestionButton_, &QPushButton::clicked, practicePage_,
            [this] { showQuestion(currentQuestionIndex_ + 1); });
    QObject::connect(questionListButton_, &QPushButton::clicked,
            practicePage_, [this] { toggleQuestionNavigator(); });
    QObject::connect(submitButton_, &QPushButton::clicked, practicePage_, [this] { submitAttempt(); });
    practiceLayout->addWidget(practiceTitleLabel_);
    progressBar_ = new QWidget;
    auto* progress = new QHBoxLayout(progressBar_);
    progress->setContentsMargins(0, 0, 0, 0);
    auto* info = new QVBoxLayout;
    info->setSpacing(2);
    info->addWidget(practiceProgressLabel_);
    timingLabel_ = new QLabel;
    timingLabel_->setObjectName(QStringLiteral("detail"));
    timingLabel_->setAccessibleName(QStringLiteral("答题用时"));
    timingLabel_->setTextFormat(Qt::PlainText);
    timingLabel_->setWordWrap(true);
    timingLabel_->hide();
    info->addWidget(timingLabel_);
    progress->addLayout(info, 1);
    moduleButton_ = new QPushButton(QStringLiteral("划分模块"));
    moduleButton_->setObjectName(QStringLiteral("smallButton"));
    moduleButton_->setToolTip(QStringLiteral("按本次题号范围设置计时模块"));
    moduleButton_->hide();
    progress->addWidget(moduleButton_);
    practiceLayout->addWidget(progressBar_);
    QObject::connect(moduleButton_, &QPushButton::clicked, this, &PracticePageController::editModules);
    displayTimer_.setInterval(500);
    QObject::connect(&displayTimer_, &QTimer::timeout, this, [this] {
        updateTiming();
        refreshTimeLabel();
    });
    autoAdvance_.setSingleShot(true);
    QObject::connect(&autoAdvance_, &QTimer::timeout, this, [this] {
        if (currentQuestionIndex_ + 1 < session_->questions.size()) showQuestion(currentQuestionIndex_ + 1);
        else submitAttempt();
    });
    practiceLayout->addWidget(questionScroll_);
    practiceLayout->addWidget(practiceControlBar_);

    questionNavigator_ = new ui::QuestionNavigator(practicePage_);
    QObject::connect(questionNavigator_, &ui::QuestionNavigator::questionSelected,
            practicePage_, [this](int index) { showQuestion(index); });

    // 非模态确认气泡是答题页的覆盖层，不进入主布局，因此出现时不会撑高窗口。
    submitConfirmationBubble_ = new QFrame(practicePage_);
    submitConfirmationBubble_->setObjectName(QStringLiteral("submitConfirmationBubble"));
    auto* confirmationLayout = new QVBoxLayout(submitConfirmationBubble_);
    confirmationLayout->setContentsMargins(10, 9, 10, 9);
    confirmationLayout->setSpacing(7);
    submitConfirmationLabel_ = new QLabel;
    submitConfirmationLabel_->setObjectName(QStringLiteral("submitConfirmationText"));
    submitConfirmationLabel_->setWordWrap(true);
    auto* confirmationActions = new QHBoxLayout;
    confirmationActions->setContentsMargins(0, 0, 0, 0);
    confirmationActions->addStretch();
    auto* cancelSubmitButton = new QPushButton(QStringLiteral("再检查一下"));
    cancelSubmitButton->setObjectName(QStringLiteral("confirmationSecondary"));
    auto* confirmSubmitButton = new QPushButton(QStringLiteral("交卷"));
    confirmSubmitButton->setObjectName(QStringLiteral("confirmationPrimary"));
    confirmationActions->addWidget(cancelSubmitButton);
    confirmationActions->addWidget(confirmSubmitButton);
    confirmationLayout->addWidget(submitConfirmationLabel_);
    confirmationLayout->addLayout(confirmationActions);
    submitConfirmationBubble_->setFixedWidth(232);
    submitConfirmationBubble_->hide();
    QObject::connect(cancelSubmitButton, &QPushButton::clicked,
            practicePage_, [this] { hideSubmitConfirmation(); });
    QObject::connect(confirmSubmitButton, &QPushButton::clicked,
            practicePage_, [this] { confirmSubmitAttempt(); });
    practicePage_->installEventFilter(this);
    // At build time the page may not yet be parented to the stacked widget.
    card_->window()->installEventFilter(this);
    QObject::connect(qApp, &QCoreApplication::aboutToQuit, this, [this] {
        if (answering_) saveDraft();
    });
}

QWidget* PracticePageController::controlBar() const { return practiceControlBar_; }

int PracticePageController::currentOptionCount() const {
    if (currentQuestionIndex_ < 0 || currentQuestionIndex_ >= session_->questions.size()) return 0;
    return static_cast<int>(
        session_->questions.at(currentQuestionIndex_).toObject().value("options").toArray().size());
}

bool PracticePageController::isCurrentPage() const {
    return pages_->currentWidget() == practicePage_;
}

void PracticePageController::startAttempt(const QString& categoryId, const QString& title,
                                          int count, bool includePreviouslyAnswered) {
    finishAttempt();
    session_->attemptTitle = title;
    practiceProgressLabel_->setText(QStringLiteral("正在创建练习 · %1 题").arg(count));
    questionLabel_->setText(QStringLiteral("请稍候…"));
    clearLayout(optionsLayout_);
    lockedPracticeViewportHeight_ = 0;
    questionScroll_->setMinimumHeight(layout_metrics::kMinimumPracticeViewportHeight);
    pages_->setCurrentWidget(practicePage_);
    QString error;
    if (!provider_->request(
            makePendingCall(ProviderRoute::AttemptCreate,
                            QJsonObject{{"categoryId", categoryId}, {"count", count},
                                        {"includePreviouslyAnswered", includePreviouslyAnswered}}).build(),
            &error))
        QMessageBox::warning(practicePage_, QStringLiteral("无法创建练习"), error);
}

void PracticePageController::requestQuestions() {
    QString error;
    if (!provider_->request(
            makePendingCall(ProviderRoute::Questions,
                            QJsonObject{{"attemptId", session_->attemptId}}).build(), &error))
        QMessageBox::warning(practicePage_, QStringLiteral("无法读取题目"), error);
}

void PracticePageController::updateMaterialsCache(const QJsonArray& materials) {
    // attempt.questions 和 attempt.solutions 各自只返回当前作答范围内实际
    // 用到的材料（见 DeclarativeProvider::hostMaterials），这里合并进同一份
    // 缓存而不是整体替换，避免答题阶段收到的材料在进入解析页后丢失。
    for (const auto& value : materials) {
        const QJsonObject material = value.toObject();
        const QString materialId = material.value("id").toString();
        if (!materialId.isEmpty()) session_->materialsById.insert(materialId, material);
    }
}

void PracticePageController::showQuestion(int index) {
    if (!answering_ || session_->questions.isEmpty()) return;
    pauseTiming();
    submitConfirmationBubble_->hide();
    currentQuestionIndex_ = qBound(0, index, static_cast<int>(session_->questions.size()) - 1);
    const QJsonObject question = session_->questions.at(currentQuestionIndex_).toObject();
    practiceProgressLabel_->setText(QStringLiteral("第 %1 / %2 题 · 已作答 %3 题")
        .arg(currentQuestionIndex_ + 1).arg(session_->questions.size())
        .arg(countAnswered(session_->answers)));
    const QString materialId = question.value("materialId").toString();
    if (materialId.isEmpty()) {
        practiceMaterialCard_->hideMaterial();
    } else {
        const QJsonObject material = session_->materialsById.value(materialId);
        practiceMaterialCard_->showMaterial(materialId, material.value("title").toString(),
                                            material.value("contentHtml").toString(),
                                            material.value("imageUrls").toArray());
    }
    markButton_->setEnabled(true);
    paperButton_->setEnabled(true);
    questionLabel_->setQuestion(QStringLiteral("<div>%1</div>")
        .arg(formatQuestionHtml(question.value("contentHtml").toString())), annotation("marks"));
    if (scratchPad_) scratchPad_->setQuestion(currentQuestionIndex_, annotation("ink"));
    clearLayout(optionsLayout_);
    const QJsonArray options = question.value("options").toArray();
    const bool multiple = question.value("type").toString() == QStringLiteral("multiple_choice");
    delete optionButtonGroup_;
    optionButtonGroup_ = multiple ? nullptr : new QButtonGroup(practicePage_);
    if (optionButtonGroup_)
        optionButtonGroup_->setExclusive(true);
    for (qsizetype optionIndex = 0; optionIndex < options.size(); ++optionIndex) {
        const QJsonObject option = options.at(optionIndex).toObject();
        // 不使用原生 RadioButton/CheckBox：macOS 会在指示器位置绘制半透明圆形
        // 选中浮层，而我们这里的选项字母已经是按钮文本的一部分，二者会产生错位。
        // QButtonGroup 继续负责单选互斥，多选则保留独立可切换行为。
        auto* button = static_cast<QAbstractButton*>(new ui::WrappedOptionButton(QStringLiteral("%1. %2")
            .arg(option.value("label").toString(), plainText(option.value("contentHtml").toString()))));
        button->setCheckable(true);
        button->setObjectName(QStringLiteral("answerOption"));
        button->setChecked(session_->answers.value(currentQuestionIndex_).contains(optionIndex));

        if (optionButtonGroup_)
            optionButtonGroup_->addButton(button);
        QObject::connect(button, &QAbstractButton::toggled, practicePage_,
                [this, optionIndex](bool checked) {
                    if (session_->questions.at(currentQuestionIndex_).toObject().value("type").toString() ==
                        QStringLiteral("multiple_choice")) chooseAnswer(static_cast<int>(optionIndex), checked);
                    else if (checked) chooseAnswer(static_cast<int>(optionIndex));
                });
        auto* optionCard = new ui::OptionCard(button);
        optionCard->setObjectName(QStringLiteral("answerOptionCard"));
        optionCard->setProperty("checked", button->isChecked());
        auto* optionLayout = new QVBoxLayout(optionCard);
        optionLayout->setContentsMargins(8, 7, 8, 8);
        optionLayout->setSpacing(4);
        optionLayout->addWidget(button);
        QObject::connect(button, &QAbstractButton::toggled, optionCard,
                [optionCard](bool checked) {
                    optionCard->setProperty("checked", checked);
                    optionCard->style()->unpolish(optionCard);
                    optionCard->style()->polish(optionCard);
                });
        const QString imageUrl = option.value("imageUrl").toString();
        if (!imageUrl.isEmpty()) {
            QPixmap pixmap(QUrl(imageUrl).toLocalFile());
            if (!pixmap.isNull()) {
                auto* image = new ui::ResponsiveOptionImage(pixmap);
                image->setObjectName(QStringLiteral("answerOptionImage"));
                image->setToolTip(QStringLiteral("选项 %1 的原卷图片").arg(option.value("label").toString()));
                optionLayout->addWidget(image);
            }
        }
        optionsLayout_->addWidget(optionCard);
        const int choice = static_cast<int>(optionIndex);
        button->setToolTip(QStringLiteral("右键排除或恢复，左键选择"));
        auto toggle = [this, button, choice] {
            if (!answering_) return;
            autoAdvance_.stop();
            if (button->isChecked()) {
                QToolTip::showText(QCursor::pos(), QStringLiteral("已选答案不能排除，请先更改选择"), button);
                return;
            }
            setExcluded(choice, !button->property("excluded").toBool());
        };
        for (QWidget* target : {static_cast<QWidget*>(button), static_cast<QWidget*>(optionCard)}) {
            target->setContextMenuPolicy(Qt::CustomContextMenu);
            QObject::connect(target, &QWidget::customContextMenuRequested, button, toggle);
        }
    }
    for (const auto& value : annotation("excluded")) setExcluded(value.toInt(-1), true);
    previousQuestionButton_->setEnabled(currentQuestionIndex_ > 0);
    nextQuestionButton_->setEnabled(currentQuestionIndex_ + 1 < session_->questions.size());
    questionScroll_->verticalScrollBar()->setValue(0);
    if (lockedPracticeViewportHeight_ == 0)
        QTimer::singleShot(0, practicePage_, [this] { lockCompactPracticeHeight(); });
    refreshQuestionNavigator();
    timingLabel_->show();
    moduleButton_->show();
    refreshTimeLabel();
    saveDraft();
    resumeTiming();
}

QJsonArray PracticePageController::annotation(const QString& key) const {
    return annotations_.value(QString::number(currentQuestionIndex_)).toObject().value(key).toArray();
}

void PracticePageController::setAnnotation(const QString& key, const QJsonArray& values) {
    if (!answering_) return;
    const QString index = QString::number(currentQuestionIndex_);
    auto row = annotations_.value(index).toObject();
    if (values.isEmpty()) row.remove(key);
    else row.insert(key, values);
    if (row.isEmpty()) annotations_.remove(index);
    else annotations_.insert(index, row);
    autoAdvance_.stop();
    // Batch ink strokes. Switching questions, hiding and submitting also save synchronously.
    annotationSave_.start();
}

void PracticePageController::syncScratchPad() {
    if (!answering_ || !paperButton_->isChecked() || !practicePage_->isVisible() ||
        practicePage_->window()->isMinimized()) {
        if (scratchPad_) scratchPad_->hide();
        return;
    }
    if (!scratchPad_) {
        scratchPad_ = new ui::ScratchPad(practicePage_->window());
        scratchPad_->setQuestion(currentQuestionIndex_, annotation("ink"));
        QObject::connect(scratchPad_, &ui::ScratchPad::inkChanged, this,
            [this](const QJsonArray& ink) { setAnnotation(QStringLiteral("ink"), ink); });
        QObject::connect(scratchPad_, &ui::ScratchPad::dismissed, paperButton_,
            [this] { paperButton_->setChecked(false); });
    }
    scratchPad_->openBeside(practicePage_);
}

void PracticePageController::activateOption(int choice) {
    if (!answering_ || choice < 0 || choice >= optionsLayout_->count()) return;
    auto* card = optionsLayout_->itemAt(choice)->widget();
    if (auto* button = card->findChild<QPushButton*>(QStringLiteral("answerOption"))) button->click();
}

void PracticePageController::setExcluded(int choice, bool excluded) {
    if (choice < 0 || choice >= optionsLayout_->count()) return;
    auto* card = optionsLayout_->itemAt(choice)->widget();
    auto* button = card->findChild<QPushButton*>(QStringLiteral("answerOption"));
    if (!button || button->property("excluded").toBool() == excluded) return;
    if (excluded && button->isChecked()) return;
    button->setProperty("excluded", excluded);
    button->setAccessibleDescription(excluded ? QStringLiteral("已排除，点击重新选择") : QString());
    if (auto* image = card->findChild<QLabel*>(QStringLiteral("answerOptionImage"))) {
        image->setProperty("excluded", excluded);
        image->update();
    }
    if (excluded) {
        auto* fade = new QGraphicsOpacityEffect(card);
        fade->setOpacity(0.52);
        card->setGraphicsEffect(fade);
    } else {
        card->setGraphicsEffect(nullptr);
    }
    button->update();
    auto choices = annotation("excluded");
    if (choices.contains(choice) == excluded) return;
    if (excluded) choices.append(choice);
    else {
        for (int i = choices.size() - 1; i >= 0; --i)
            if (choices.at(i).toInt(-1) == choice) choices.removeAt(i);
    }
    setAnnotation("excluded", choices);
}

void PracticePageController::chooseAnswer(int choice, bool checked) {
    if (!answering_ || currentQuestionIndex_ < 0 || currentQuestionIndex_ >= session_->answers.size()) return;
    hideSubmitConfirmation();
    setExcluded(choice, false);
    updateTiming();
    const bool multiple = session_->questions.at(currentQuestionIndex_).toObject().value("type").toString() ==
        QStringLiteral("multiple_choice");
    if (multiple) {
        if (checked) session_->answers[currentQuestionIndex_].insert(choice);
        else session_->answers[currentQuestionIndex_].remove(choice);
    } else {
        session_->answers[currentQuestionIndex_] = QSet<int>{choice};
    }
    practiceProgressLabel_->setText(QStringLiteral("第 %1 / %2 题 · 已作答 %3 题")
        .arg(currentQuestionIndex_ + 1).arg(session_->questions.size())
        .arg(countAnswered(session_->answers)));
    refreshQuestionNavigator();
    const QJsonObject question = session_->questions.at(currentQuestionIndex_).toObject();
    QJsonValue savedChoice = QString::number(choice);
    if (multiple) { QJsonArray values; for (int value : session_->answers[currentQuestionIndex_]) values.append(QString::number(value)); savedChoice = values; }
    const QJsonArray payload{QJsonObject{
        {"questionIndex", currentQuestionIndex_},
        {"questionId", question.value("id").toString()},
        {"time", session_->timing.questionMs.value(currentQuestionIndex_) / 1000}, {"flag", 0},
        {"answer", QJsonObject{{"type", multiple ? 202 : 201}, {"choice", savedChoice}}}}};
    QString error;
    // request 只发起异步 RPC，不阻塞 UI；结果统一进入 handleProviderResponse()。
    provider_->request(
        makePendingCall(ProviderRoute::SaveAnswer,
                        QJsonObject{{"attemptId", session_->attemptId}, {"answers", payload}},
                        QStringLiteral("%1-%2").arg(currentQuestionIndex_).arg(choice)).build(),
        &error);
    saveDraft();
    // 留出选中反馈再自动进入下一题。原值 120ms 几乎是"一眨眼"，在职备考用户
    // 常想先点一个答案、再核对是否改主意，根本来不及回退；默认放宽到 700ms
    // 并允许在设置里调整（practice/autoAdvanceMs），设为 0 即关闭自动跳题。
    const int advanceMs = AppSettings::autoAdvanceMs();
    if (!multiple && advanceMs > 0) autoAdvance_.start(advanceMs);
}

void PracticePageController::refreshQuestionNavigator() {
    if (!questionNavigator_) return;
    QSet<int> answered;
    for (int index = 0; index < session_->answers.size(); ++index) {
        if (!session_->answers.at(index).isEmpty()) answered.insert(index);
    }
    questionNavigator_->setState(static_cast<int>(session_->questions.size()), answered,
                                 currentQuestionIndex_);
}

void PracticePageController::toggleQuestionNavigator() {
    if (!questionNavigator_ || session_->questions.isEmpty()) return;
    if (questionNavigator_->isVisible()) {
        questionNavigator_->hide();
        return;
    }
    refreshQuestionNavigator();
    questionNavigator_->resize(300, qBound(150, questionNavigator_->sizeHint().height(), 320));
    const QPoint anchor = questionListButton_->mapToGlobal(
        QPoint(questionListButton_->width(), 0));
    QScreen* screen = QGuiApplication::screenAt(anchor);
    const QRect area = screen ? screen->availableGeometry()
                              : QRect(anchor - QPoint(320, 340), QSize(640, 680));
    int x = anchor.x() - questionNavigator_->width();
    int y = anchor.y() - questionNavigator_->height() - 8;
    if (y < area.top())
        y = questionListButton_->mapToGlobal(QPoint(0, questionListButton_->height())).y() + 8;
    x = qBound(area.left() + 4, x, area.right() - questionNavigator_->width() - 4);
    y = qBound(area.top() + 4, y, area.bottom() - questionNavigator_->height() - 4);
    questionNavigator_->move(x, y);
    questionNavigator_->show();
    questionNavigator_->raise();
}

QJsonArray PracticePageController::answerPayload() {
    updateTiming();
    QJsonArray payload;
    for (qsizetype index = 0; index < session_->questions.size(); ++index) {
        const QSet<int> selected = session_->answers.value(index);
        const bool multiple = session_->questions.at(index).toObject().value("type").toString() == QStringLiteral("multiple_choice");
        QJsonValue choice;
        if (multiple) {
            QJsonArray selections; for (int value : selected) selections.append(QString::number(value));
            choice = selections;
        } else {
            choice = selected.isEmpty() ? QJsonValue(QJsonValue::Null)
                                        : QJsonValue(QString::number(*selected.constBegin()));
        }
        payload.append(QJsonObject{
            {"questionIndex", index},
            {"questionId", session_->questions.at(index).toObject().value("id").toString()},
            {"time", session_->timing.questionMs.value(index) / 1000}, {"flag", 0},
            {"answer", QJsonObject{{"type", multiple ? 202 : 201}, {"choice", choice}}}});
    }
    return payload;
}

void PracticePageController::submitAttempt() {
    if (!answering_) return;
    pauseTiming();
    refreshTimeLabel();
    const int answered = countAnswered(session_->answers);
    const int unanswered = session_->answers.size() - answered;
    submitConfirmationLabel_->setText(unanswered > 0
        ? QStringLiteral("还有 %1 题未作答，确定交卷吗？").arg(unanswered)
        : QStringLiteral("已完成全部题目，确定交卷吗？"));
    submitConfirmationBubble_->adjustSize();
    positionSubmitConfirmation();
    submitConfirmationBubble_->show();
    submitConfirmationBubble_->raise();
}

void PracticePageController::hideSubmitConfirmation() {
    if (submitConfirmationBubble_) submitConfirmationBubble_->hide();
    resumeTiming();
}

void PracticePageController::positionSubmitConfirmation() {
    if (!submitConfirmationBubble_ || !practiceControlBar_) return;
    const int x = qMax(4, practicePage_->width() -
                             submitConfirmationBubble_->width() - 4);
    const int y = qMax(4, practiceControlBar_->y() -
                             submitConfirmationBubble_->height() -
                                 layout_metrics::kSubmitBubbleInset);
    submitConfirmationBubble_->move(x, y);
}

void PracticePageController::confirmSubmitAttempt() {
    if (!answering_) return;
    saveDraft();
    finishAttempt();
    submitButton_->setEnabled(false);
    practiceProgressLabel_->setText(QStringLiteral("正在保存答案…"));
    QString error;
    if (!provider_->request(
            makePendingCall(ProviderRoute::FinalSave,
                            QJsonObject{{"attemptId", session_->attemptId},
                                        {"answers", answerPayload()}}).build(),
            &error)) {
        resumeAfterSubmitError();
        QMessageBox::warning(practicePage_, QStringLiteral("保存失败"), error);
    }
}

void PracticePageController::sendSubmit() {
    practiceProgressLabel_->setText(QStringLiteral("正在交卷…"));
    QString error;
    if (!provider_->request(
            makePendingCall(ProviderRoute::Submit,
                            QJsonObject{{"attemptId", session_->attemptId}}).build(), &error)) {
        resumeAfterSubmitError();
        QMessageBox::warning(practicePage_, QStringLiteral("交卷失败"), error);
    }
}

void PracticePageController::saveDraft() {
    if (!answering_ || providerId_->isEmpty() || session_->attemptId.isEmpty() || session_->questions.isEmpty()) return;
    // UI 当前状态先组装为 DTO，再交给 Core 持久化；控制器不关心文件路径和
    // 原子写入细节，这与 Controller -> Service 的分层方式一致。
    DraftSnapshot snapshot;
    snapshot.providerId = *providerId_;
    snapshot.attemptId = session_->attemptId;
    snapshot.title = session_->attemptTitle;
    snapshot.questions = session_->questions;
    for (auto it = session_->materialsById.constBegin(); it != session_->materialsById.constEnd(); ++it)
        snapshot.materials.append(it.value());
    updateTiming();
    snapshot.questionMs = session_->timing.questionMs;
    snapshot.modules = session_->timing.modules;
    annotationSave_.stop();
    snapshot.annotations = annotations_;
    snapshot.selections = session_->answers;
    // Keep the v2 single-choice projection readable by older clients.
    snapshot.answers.reserve(session_->answers.size());
    for (const QSet<int>& choices : session_->answers)
        snapshot.answers.append(choices.isEmpty() ? -1 : *choices.constBegin());
    snapshot.currentQuestionIndex = currentQuestionIndex_;
    QString error;
    if (!draftStore_->save(snapshot, &error))
        qWarning("Unable to save draft: %s", qPrintable(error));
}

bool PracticePageController::maybeRestoreDraft() {
    if ((*draftRestoreChecked_) || providerId_->isEmpty()) return false;
    (*draftRestoreChecked_) = true;
    QString error;
    QList<DraftSnapshot> drafts = draftStore_->list(*providerId_, &error);
    while (!drafts.isEmpty()) {
        const ui::DraftDecision decision = ui::chooseDraft(practicePage_, drafts);
        if (decision.choice == ui::DraftChoice::Later) return false;
        if (decision.index < 0 || decision.index >= drafts.size()) return false;
        if (decision.choice == ui::DraftChoice::Discard) {
            draftStore_->clearAttempt(*providerId_, drafts.at(decision.index).attemptId, &error);
            drafts.removeAt(decision.index);
            continue;
        }
        const DraftSnapshot snapshot = drafts.at(decision.index);
        if (!provider_->restoreLocalAttempt(snapshot.questions, session_->attemptHasAnswerKey, &error)) {
            QMessageBox::warning(practicePage_, QStringLiteral("无法恢复练习"), error);
            return false;
        }
        annotations_ = snapshot.annotations;
        session_->attemptId = snapshot.attemptId;
        session_->attemptTitle = snapshot.title;
        session_->questions = snapshot.questions;
        updateMaterialsCache(snapshot.materials);
        session_->answers.clear();
        session_->answers.reserve(static_cast<int>(session_->questions.size()));
        for (int index = 0; index < session_->questions.size(); ++index) {
            const int restored = index < snapshot.answers.size() ? snapshot.answers.at(index) : -1;
            session_->answers.append(snapshot.selections.value(index,
                restored >= 0 ? QSet<int>{restored} : QSet<int>{}));
        }
        session_->timing.reset(session_->questions, snapshot.title, snapshot.questionMs, snapshot.modules);
        answering_ = true;
        lockedPracticeViewportHeight_ = 0;
        submitButton_->setEnabled(true);
        pages_->setCurrentWidget(practicePage_);
        showQuestion(qBound(0, snapshot.currentQuestionIndex,
                            static_cast<int>(session_->questions.size()) - 1));
        return true;
    }
    return false;
}

int PracticePageController::answerViewportMaximumHeight() const {
    if (*uiSize_ == UiSize::Small) return 260;
    if (*uiSize_ == UiSize::Large) return 480;
    return 360;
}

void PracticePageController::lockCompactPracticeHeight() {
    if (pages_->currentWidget() != practicePage_ || session_->questions.isEmpty()) return;
    questionContentLayout_->activate();
    const int contentHeight = questionContentLayout_->sizeHint().height() + 4;
    lockedPracticeViewportHeight_ = qBound(150, contentHeight,
                                           answerViewportMaximumHeight());
    questionScroll_->setMinimumHeight(layout_metrics::kMinimumPracticeViewportHeight);
    questionScroll_->verticalScrollBar()->setSingleStep(24);

    const auto* root = qobject_cast<QVBoxLayout*>(card_->layout());
    const auto* practice = qobject_cast<QVBoxLayout*>(practicePage_->layout());
    if (!root || !practice) return;
    const QMargins margins = root->contentsMargins();
    const QMargins pageMargins = practice->contentsMargins();
    const int fixedHeight = margins.top() + margins.bottom() +
        headerBar_->height() + (resizeHandle_ ? resizeHandle_->height() : 0) + root->spacing() * 2 +
        pageMargins.top() + pageMargins.bottom() +
        progressBar_->sizeHint().height() +
        practiceControlBar_->height() + practice->spacing() * 2;
    const int totalHeight = fixedHeight + lockedPracticeViewportHeight_;
    const QPoint oldTopRight = practicePage_->window()->frameGeometry().topRight();
    practicePage_->window()->resize(practicePage_->window()->width(), totalHeight);
    if (practicePage_->window()->isVisible())
        practicePage_->window()->move(oldTopRight.x() - practicePage_->window()->width() + 1, oldTopRight.y());
}

void PracticePageController::handleResize() {
    if (submitConfirmationBubble_ && submitConfirmationBubble_->isVisible())
        positionSubmitConfirmation();
    if (pages_->currentWidget() != practicePage_ || session_->questions.isEmpty() || !questionScroll_) return;
    const auto* root = qobject_cast<QVBoxLayout*>(card_->layout());
    const auto* practice = qobject_cast<QVBoxLayout*>(practicePage_->layout());
    if (!root || !practice) return;
    const QMargins rootMargins = root->contentsMargins();
    const QMargins pageMargins = practice->contentsMargins();
    const int fixedHeight = rootMargins.top() + rootMargins.bottom() +
        headerBar_->height() + (resizeHandle_ ? resizeHandle_->height() : 0) + root->spacing() * 2 +
        pageMargins.top() + pageMargins.bottom() +
        progressBar_->sizeHint().height() +
        practiceControlBar_->height() + practice->spacing() * 2;
    const int viewportHeight = qMax(layout_metrics::kMinimumPracticeViewportHeight,
                                    practicePage_->window()->height() - fixedHeight);
    lockedPracticeViewportHeight_ = viewportHeight;
}

void PracticePageController::resetForNewQuestions() {
    pauseTiming();
    annotations_ = {};
    session_->timing.reset(session_->questions, session_->attemptTitle);
    answering_ = true;
    session_->answers.clear();
    session_->answers.resize(static_cast<int>(session_->questions.size()));
    submitButton_->setEnabled(true);
    showQuestion(0);
    pages_->setCurrentWidget(practicePage_);
}

bool PracticePageController::eventFilter(QObject* watched, QEvent* event) {
    if (watched == practicePage_ && event->type() == QEvent::Hide) {
        pauseTiming();
        if (scratchPad_) scratchPad_->hide();
        if (answering_) saveDraft();
    } else if (watched == practicePage_ && event->type() == QEvent::Show) {
        syncScratchPad();
        resumeTiming();
    } else if (event->type() == QEvent::WindowStateChange && watched == practicePage_->window()) {
        syncScratchPad();
        if (practicePage_->window()->isMinimized()) pauseTiming();
        else resumeTiming();
    }
    return false;
}

void PracticePageController::updateTiming() {
    if (!clock_.isValid()) return;
    const qint64 now = clock_.elapsed();
    session_->timing.add(currentQuestionIndex_, now - lastTickMs_);
    lastTickMs_ = now;
}

void PracticePageController::pauseTiming() {
    updateTiming();
    clock_.invalidate();
    displayTimer_.stop();
    autoAdvance_.stop();
}

void PracticePageController::resumeTiming() {
    if (!answering_ || editingModules_ || clock_.isValid() || !practicePage_->isVisible() ||
        practicePage_->window()->isMinimized() || !submitConfirmationBubble_->isHidden()) return;
    lastTickMs_ = 0;
    clock_.start();
    displayTimer_.start();
}

void PracticePageController::refreshTimeLabel() {
    const auto& timing = session_->timing;
    if (currentQuestionIndex_ >= timing.modules.size()) return;
    const QString module = timing.modules.at(currentQuestionIndex_);
    const QString questionTime = AttemptTiming::format(timing.questionMs.at(currentQuestionIndex_));
    const QString moduleTime = AttemptTiming::format(timing.moduleMs.value(module));
    const auto metrics = timingLabel_->fontMetrics();
    const QString shortName = metrics.elidedText(module, Qt::ElideRight,
        metrics.horizontalAdvance(QStringLiteral("资料分析题")));
    const QString text = QStringLiteral("本题 %1    %2 %3").arg(questionTime, shortName, moduleTime);
    if (timingLabel_->text() != text) timingLabel_->setText(text);
    timingLabel_->setToolTip(QStringLiteral("当前模块 %1 · %2\n本次练习共 %3")
        .arg(module, moduleTime, AttemptTiming::format(timing.totalMs)));
}

void PracticePageController::editModules() {
    if (!answering_) return;
    editingModules_ = true;
    pauseTiming();
    hideSubmitConfirmation();
    const QString attempt = session_->attemptId;
    auto& timing = session_->timing;
    QDialog dialog(practicePage_);
    dialog.setWindowTitle(QStringLiteral("划分计时模块"));
    dialog.setStyleSheet(QStringLiteral("QDialog QLabel { color: palette(window-text); }"));
    auto* form = new QFormLayout(&dialog);
    auto* name = new QComboBox;
    name->setEditable(true);
    QStringList names = timing.modules;
    names.removeDuplicates();
    name->addItems(names);
    name->setCurrentText(timing.modules.at(currentQuestionIndex_));
    name->lineEdit()->setMaxLength(120);
    name->lineEdit()->selectAll();
    form->addRow(QStringLiteral("模块名称"), name);
    auto* first = new QSpinBox;
    auto* last = new QSpinBox;
    for (auto* field : {first, last}) {
        field->setRange(1, static_cast<int>(timing.modules.size()));
        field->setValue(currentQuestionIndex_ + 1);
    }
    QObject::connect(first, qOverload<int>(&QSpinBox::valueChanged), last, [last](int n) { if (last->value() < n) last->setValue(n); });
    QObject::connect(last, qOverload<int>(&QSpinBox::valueChanged), first, [first](int n) { if (first->value() > n) first->setValue(n); });
    form->addRow(QStringLiteral("从第几题"), first);
    form->addRow(QStringLiteral("到第几题"), last);
    form->addRow(new QLabel(QStringLiteral("按本次练习的顺序划分，已用时间随题归入新模块。")));
    auto* actions = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    auto* ok = actions->button(QDialogButtonBox::Ok);
    ok->setText(QStringLiteral("应用"));
    actions->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));
    QObject::connect(name, &QComboBox::editTextChanged, ok,
        [ok](const QString& text) { ok->setEnabled(!text.trimmed().isEmpty()); });
    QObject::connect(actions, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(actions, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    form->addRow(actions);
    if (dialog.exec() == QDialog::Accepted && answering_ && session_->attemptId == attempt) {
        timing.assignModule(first->value() - 1, last->value() - 1, name->currentText());
        saveDraft();
    }
    editingModules_ = false;
    refreshTimeLabel();
    resumeTiming();
}

void PracticePageController::finishAttempt() {
    pauseTiming();
    answering_ = false;
    annotationSave_.stop();
    paperButton_->setChecked(false);
    paperButton_->setEnabled(false);
    markButton_->setChecked(false);
    markButton_->setEnabled(false);
    submitConfirmationBubble_->hide();
    moduleButton_->hide();
    timingLabel_->hide();
}

void PracticePageController::resumeAfterSubmitError() {
    answering_ = true;
    submitButton_->setEnabled(true);
    showQuestion(currentQuestionIndex_);
}

}  // namespace quizpane
