#include "VideoPreview.h"

#include <QHideEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QShortcut>
#include <QVBoxLayout>

VideoPreview::VideoPreview() {
    controls = new VideoControls;
    controls->hide();

    connect(controls, &VideoControls::user_seek, &mpv, &MpvHandler::seekTo);
    connect(&mpv, &MpvHandler::positionChanged, controls, &VideoControls::setPosition);
    connect(&mpv, &MpvHandler::durationChanged, controls, &VideoControls::setDuration);
    connect(&mpv, &MpvHandler::pausedChanged, controls, &VideoControls::setPaused);

    connect(&mpv, &MpvHandler::ended, this, [this](bool failed) { //mpv can report it failed
        broken = failed;
        update();
    });

    connect(&mpv, &MpvHandler::frameReady, this, [this] { update(); });

    setMouseTracking(true);
    hide_timer.setSingleShot(true);

    connect(&hide_timer, &QTimer::timeout, this, [this] {
        if (controls->shouldShow()) { hide_timer.start(150); return; }
        controls->hide();
    });

    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->addWidget(controls, 0, Qt::AlignBottom);

    auto pause = new QShortcut(Qt::Key_Space, this);
    pause->setAutoRepeat(false);
    connect(pause, &QShortcut::activated, this, [this] { mpv.togglePause(); });
}

bool VideoPreview::load(QString path, QMimeType type) {
    if (!type.name().startsWith("video/")) return false;
    broken = false;
    mpv.load(path);
    return true;
}

void VideoPreview::hideEvent(QHideEvent* event) {
    QWidget::hideEvent(event);
    if (!event->spontaneous()) mpv.stop(); //only stop if disturbed by this app
}

void VideoPreview::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.fillRect(rect(), Qt::black);
    if (broken) {
        painter.drawText(rect(), Qt::AlignCenter, "cant play this");
        return;
    }
    mpv.draw(painter, rect());
}

void VideoPreview::mouseMoveEvent(QMouseEvent*) {
    controls->show();
    hide_timer.start(1000);
}

void VideoPreview::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) mpv.togglePause();
}

void VideoPreview::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Left) mpv.skip(-1);
    else if (event->key() == Qt::Key_Right) mpv.skip(1);
    else return QWidget::keyPressEvent(event);
}