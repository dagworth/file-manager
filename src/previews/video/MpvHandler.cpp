#include "MpvHandler.h"
#include <clocale>
#include <iostream>

#include <QFileInfo>

MpvHandler::MpvHandler() {
    setlocale(LC_NUMERIC, "C");
    mpv = mpv_create();
    if (!mpv) qFatal("couldnt start mpv");
    mpv_set_option_string(mpv, "vo", "libmpv");
    mpv_set_option_string(mpv, "hwdec", "vaapi-copy,auto-copy");
    mpv_set_option_string(mpv, "osd-level", "0");
    mpv_initialize(mpv);

    mpv_render_param params[] = {
        {MPV_RENDER_PARAM_API_TYPE, const_cast<char*>(MPV_RENDER_API_TYPE_SW)}, //uses memory instead of opengl
        {MPV_RENDER_PARAM_INVALID, nullptr},
    };

    if (mpv_render_context_create(&renderer, mpv, params) < 0) qFatal("couldnt start the mpv renderer");
    mpv_observe_property(mpv, 0, "time-pos", MPV_FORMAT_DOUBLE);
    mpv_observe_property(mpv, 0, "duration", MPV_FORMAT_DOUBLE);
    mpv_observe_property(mpv, 0, "pause", MPV_FORMAT_FLAG);

    mpv_set_wakeup_callback(mpv, [](void* self) {
        auto handler = static_cast<MpvHandler*>(self);
        QMetaObject::invokeMethod(handler, [handler] { handler->handleEvents(); }, Qt::QueuedConnection);
    }, this);
    mpv_render_context_set_update_callback(renderer, [](void* self) {
        auto handler = static_cast<MpvHandler*>(self);
        QMetaObject::invokeMethod(handler, [handler] { emit handler->frameReady(); }, Qt::QueuedConnection);
    }, this);
}

MpvHandler::~MpvHandler() {
    mpv_render_context_free(renderer);
    mpv_terminate_destroy(mpv);
}

void MpvHandler::load(QString path) {
    command({"set", "pause", "yes"});
    command({"loadfile", QFileInfo(path).absoluteFilePath().toUtf8()});
}

void MpvHandler::stop() {
    command({"stop"});
}

void MpvHandler::togglePause() {
    command({"cycle", "pause"});
}

void MpvHandler::seekTo(int ms) {
    command({"seek", QByteArray::number(ms / 1000.0), "absolute+exact"});
}

void MpvHandler::skip(int seconds) {
    command({"seek", QByteArray::number(seconds)});
}

void MpvHandler::command(QList<QByteArray> args) {
    QList<const char*> list;
    for (const QByteArray& arg : args) list.append(arg.constData());
    list.append(nullptr);
    mpv_command_async(mpv, 0, list.data());
}

void MpvHandler::handleEvents() {
    while (true) {
        mpv_event* event = mpv_wait_event(mpv, 0);
        if (event->event_id == MPV_EVENT_NONE) break;

        if (event->event_id == MPV_EVENT_END_FILE) {
            emit ended(static_cast<mpv_event_end_file*>(event->data)->reason == MPV_END_FILE_REASON_ERROR);
        }
        else if (event->event_id == MPV_EVENT_PROPERTY_CHANGE) {
            auto property = static_cast<mpv_event_property*>(event->data);
            if (qstrcmp(property->name, "pause") == 0) {
                emit pausedChanged(property->data && *static_cast<int*>(property->data));
                continue;
            }
            const int ms = property->data ? *static_cast<double*>(property->data) * 1000 : 0;
            if (qstrcmp(property->name, "duration") == 0) emit durationChanged(ms);
            else emit positionChanged(ms);
        }
    }
}

void MpvHandler::draw(QPainter& painter, QRect rect) {
    QImage frame(rect.size() * painter.device()->devicePixelRatio(), QImage::Format_ARGB32_Premultiplied);
    if (frame.isNull()) return;

    int frameSize[] = {frame.width(), frame.height()};
    size_t stride = frame.bytesPerLine();
    int wait = 0;
    mpv_render_param params[] = {
        {MPV_RENDER_PARAM_SW_SIZE, frameSize},
        {MPV_RENDER_PARAM_SW_FORMAT, const_cast<char*>("bgr0")},
        {MPV_RENDER_PARAM_SW_STRIDE, &stride},
        {MPV_RENDER_PARAM_SW_POINTER, frame.bits()},
        {MPV_RENDER_PARAM_BLOCK_FOR_TARGET_TIME, &wait},
        {MPV_RENDER_PARAM_INVALID, nullptr},
    };
    if (mpv_render_context_render(renderer, params) < 0) return;

    painter.setCompositionMode(QPainter::CompositionMode_Plus);
    painter.drawImage(rect, frame);
}
