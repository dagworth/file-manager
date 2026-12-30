#pragma once

#include <QMimeType>
#include <QWidget>

class FilePreview {
    public:
        virtual bool load(QString path, QMimeType type) = 0;
        virtual QWidget* widget() = 0;
};