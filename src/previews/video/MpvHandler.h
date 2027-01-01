#pragma once

#include <QObject>
#include <QPainter>
#include <mpv/client.h>
#include <mpv/render.h>

class MpvHandler : public QObject {
    Q_OBJECT
    public:
        MpvHandler();
        ~MpvHandler() override;
        void load(QString path); //starts paused
        void stop();
        void togglePause();
        void seekTo(int ms);
        void skip(int seconds); //negative goes back
        void draw(QPainter& painter, QRect rect);
    signals:
        void positionChanged(int ms);
        void durationChanged(int ms);
        void pausedChanged(bool paused);
        void ended(bool failed); //failed means mpv couldnt play the file
        void frameReady();
    private:
        mpv_handle* mpv;
        mpv_render_context* renderer = nullptr; //gives us the frames

        void command(QList<QByteArray> args);
        void handleEvents();
};
