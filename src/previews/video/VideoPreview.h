#pragma once

#include "../FilePreview.h"
#include "MpvHandler.h"
#include "VideoControls.h"
#include <QTimer>

class VideoPreview : public QWidget, public FilePreview {
    public:
        VideoPreview();
        bool load(QString path, QMimeType type) override;
        QWidget* widget() override { return this; }
    protected:
        void hideEvent(QHideEvent* event) override;
        void paintEvent(QPaintEvent* event) override;
        void mouseMoveEvent(QMouseEvent* event) override;
        void mousePressEvent(QMouseEvent* event) override;
        void keyPressEvent(QKeyEvent* event) override;
    private:
        MpvHandler mpv;
        VideoControls* controls;
        QTimer hide_timer;
        bool broken = false;
};