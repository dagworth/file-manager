#pragma once

#include "../FilePreview.h"
#include <QPixmap>

class ImagePreview : public QWidget, public FilePreview {
    public:
        bool load(QString path, QMimeType type) override;
        QWidget* widget() override { return this; }
    protected:
        void paintEvent(QPaintEvent* event) override;
    private:
        QPixmap image;
};