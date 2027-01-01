#include "VideoControls.h"

#include <QHBoxLayout>
#include <QProxyStyle>
#include <QSignalBlocker>
#include <QTime>

class SeekBarStyle : public QProxyStyle {
    public:
        int styleHint(StyleHint hint, const QStyleOption* option, const QWidget* widget, QStyleHintReturn* data) const override {
            if (hint == SH_Slider_AbsoluteSetButtons) return Qt::LeftButton;
            return QProxyStyle::styleHint(hint, option, widget, data);
        }
};

static QString formatTime(int ms) {
    const bool has_hours = ms >= 60 * 60 * 1000;
    return QTime(0, 0).addMSecs(ms).toString(has_hours ? "hh:mm:ss" : "mm:ss");
}

VideoControls::VideoControls() {
    bar = new QSlider(Qt::Horizontal);
    bar->setFocusPolicy(Qt::NoFocus);
    bar->setCursor(Qt::PointingHandCursor);
    bar->setStyleSheet(
        "QSlider { min-height: 24px; padding: 0 12px; border-radius: 8px; background: rgba(0, 0, 0, 160); }"
        "QSlider::groove:horizontal { height: 4px; border-radius: 2px; background: rgba(255, 255, 255, 80); }"
        "QSlider::sub-page:horizontal { border-radius: 2px; background: white; }"
        "QSlider::handle:horizontal { width: 12px; margin: -4px 0; border-radius: 6px; background: white; }"
    );

    auto seekBarStyle = new SeekBarStyle;
    seekBarStyle->setParent(bar);
    bar->setStyle(seekBarStyle);

    label = new QLabel;
    label->setStyleSheet("color: white; background: rgba(0, 0, 0, 160); border-radius: 8px; padding: 6px 12px;");
    label->setAlignment(Qt::AlignCenter);

    auto layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);
    layout->addWidget(bar, 1, Qt::AlignBottom); //when paused, bar goes up because its center aligned without this
    layout->addWidget(label);

    connect(bar, &QSlider::valueChanged, this, &VideoControls::user_seek);
}

void VideoControls::setPosition(int ms) {
    const QSignalBlocker blocker(bar);
    if (!bar->isSliderDown()) bar->setValue(ms); //if user is dragging
    updateTime();
}

void VideoControls::setDuration(int ms) {
    const QSignalBlocker blocker(bar);
    bar->setMaximum(ms);
    updateTime();
}

void VideoControls::setPaused(bool now_paused) {
    paused = now_paused;
    updateTime();
}

bool VideoControls::shouldShow() {
    return underMouse() || bar->isSliderDown();
}

void VideoControls::updateTime() {
    label->setText((paused ? "paused\n" : "") + formatTime(bar->value()) + " / " + formatTime(bar->maximum()));
}