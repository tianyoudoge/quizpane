#pragma once

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSlider>
#include <QStringList>
#include <QVBoxLayout>

#include <array>
#include <functional>
#include <utility>

namespace quizpane::ui {

// A persistent-in-use popup: changing a step never dismisses the controls.
// The host owns persistence and applies changes to the actual reading surface.
class ReadingSizePopup final : public QFrame {
public:
    ReadingSizePopup(int savedPixels, int defaultPixels, bool light,
                     std::function<void(int)> onChanged, QWidget* parent = nullptr)
        : QFrame(parent, Qt::Popup), defaultPixels_(defaultPixels),
          onChanged_(std::move(onChanged)) {
        setObjectName(QStringLiteral("readingSizePopup"));
        setAccessibleName(QStringLiteral("阅读大小"));
        setFixedWidth(300);
        setStyleSheet(QStringLiteral(R"(
QFrame#readingSizePopup { background: %1; border: 1px solid %2; border-radius: 10px; }
QFrame#readingSizePopup QLabel { color: %3; background: transparent; font-size: 13px; }
QFrame#readingSizePopup QPushButton { color: %3; background: %4; border: none;
    border-radius: 6px; padding: 6px 10px; font-size: 13px; }
QFrame#readingSizePopup QPushButton:disabled { color: %2; }
QFrame#readingSizePopup QPushButton:focus { border: 1px solid %3; }
QFrame#readingSizePopup QSlider::groove:horizontal { height: 4px; background: %2; border-radius: 2px; }
QFrame#readingSizePopup QSlider::handle:horizontal { width: 16px; margin: -6px 0;
    background: %3; border-radius: 8px; }
)").arg(light ? QStringLiteral("#f7f8fa") : QStringLiteral("#20242b"),
          light ? QStringLiteral("#ccd1d8") : QStringLiteral("#555e6a"),
          light ? QStringLiteral("#253140") : QStringLiteral("#e0e5eb"),
          light ? QStringLiteral("#e7ebf0") : QStringLiteral("#343b45")));

        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(16, 14, 16, 14);
        layout->setSpacing(12);
        auto* heading = new QHBoxLayout;
        heading->addWidget(new QLabel(QStringLiteral("阅读大小")));
        heading->addStretch();
        sizeLabel_ = new QLabel;
        sizeLabel_->setObjectName(QStringLiteral("readingSizeDescription"));
        heading->addWidget(sizeLabel_);
        layout->addLayout(heading);

        auto* controls = new QHBoxLayout;
        smaller_ = new QPushButton(QStringLiteral("A−"));
        smaller_->setObjectName(QStringLiteral("readingSizeSmaller"));
        smaller_->setAccessibleName(QStringLiteral("文字缩小一档"));
        larger_ = new QPushButton(QStringLiteral("A+"));
        larger_->setObjectName(QStringLiteral("readingSizeLarger"));
        larger_->setAccessibleName(QStringLiteral("文字放大一档"));
        slider_ = new QSlider(Qt::Horizontal);
        slider_->setObjectName(QStringLiteral("readingSizeSlider"));
        slider_->setAccessibleName(QStringLiteral("阅读文字大小"));
        slider_->setRange(0, static_cast<int>(sizes_.size()) - 1);
        slider_->setPageStep(1);
        slider_->setTickPosition(QSlider::TicksBelow);
        slider_->setTickInterval(1);
        controls->addWidget(smaller_);
        controls->addWidget(slider_, 1);
        controls->addWidget(larger_);
        layout->addLayout(controls);

        preview_ = new QLabel(QStringLiteral("下列说法中，哪一项是正确的？\n\nA. 选择适合自己的大小，让每一道题都读得轻松。"));
        preview_->setObjectName(QStringLiteral("readingSizePreview"));
        preview_->setWordWrap(true);
        preview_->setTextFormat(Qt::PlainText);
        // Keep the controls stationary as the preview gains lines.
        preview_->setFixedHeight(180);
        preview_->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        layout->addWidget(preview_);

        auto* footer = new QHBoxLayout;
        reset_ = new QPushButton(QStringLiteral("恢复默认"));
        reset_->setObjectName(QStringLiteral("resetReadingSize"));
        auto* done = new QPushButton(QStringLiteral("完成"));
        done->setObjectName(QStringLiteral("readingSizeDone"));
        footer->addWidget(reset_);
        footer->addStretch();
        footer->addWidget(done);
        layout->addLayout(footer);

        sync(savedPixels);
        connect(slider_, &QSlider::valueChanged, this, [this](int index) {
            const int pixels = sizes_.at(index);
            sync(pixels);
            if (onChanged_) onChanged_(pixels);
        });
        connect(smaller_, &QPushButton::clicked, this,
                [this] { slider_->setValue(slider_->value() - 1); });
        connect(larger_, &QPushButton::clicked, this,
                [this] { slider_->setValue(slider_->value() + 1); });
        connect(reset_, &QPushButton::clicked, this, [this] {
            sync(0);
            if (onChanged_) onChanged_(0);
        });
        connect(done, &QPushButton::clicked, this, &QWidget::close);
    }

private:
    void sync(int pixels) {
        const int effectivePixels = pixels == 0 ? defaultPixels_ : pixels;
        int index = 0;
        for (int candidate = 1; candidate < static_cast<int>(sizes_.size()); ++candidate)
            if (qAbs(sizes_[candidate] - effectivePixels) < qAbs(sizes_[index] - effectivePixels))
                index = candidate;
        const QSignalBlocker blocker(slider_);
        slider_->setValue(index);
        const QStringList descriptions{QStringLiteral("较小"), QStringLiteral("标准"),
            QStringLiteral("较大"), QStringLiteral("大字"), QStringLiteral("更大"),
            QStringLiteral("特大"), QStringLiteral("超大")};
        sizeLabel_->setText(pixels == 0 ? QStringLiteral("默认") : descriptions.at(index));
        preview_->setStyleSheet(QStringLiteral("QLabel#readingSizePreview { font-size: %1px; }")
                                    .arg(effectivePixels));
        smaller_->setEnabled(index > 0);
        larger_->setEnabled(index + 1 < static_cast<int>(sizes_.size()));
        reset_->setEnabled(pixels != 0);
    }

    inline static constexpr std::array<int, 7> sizes_{12, 14, 16, 18, 20, 22, 24};
    int defaultPixels_;
    std::function<void(int)> onChanged_;
    QLabel* sizeLabel_ = nullptr;
    QLabel* preview_ = nullptr;
    QSlider* slider_ = nullptr;
    QPushButton* smaller_ = nullptr;
    QPushButton* larger_ = nullptr;
    QPushButton* reset_ = nullptr;
};

}  // namespace quizpane::ui
