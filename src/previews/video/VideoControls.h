#pragma once

#include <QLabel>
#include <QSlider>

class VideoControls : public QWidget {
    Q_OBJECT
    public:
        VideoControls();
        void setPosition(int ms);
        void setDuration(int ms);
        void setPaused(bool now_paused);
        bool shouldShow();
    signals:
        void user_seek(int ms);
    private:
        QSlider* bar;
        QLabel* label;
        bool paused = false;
        void updateTime();
};