#pragma once

#include "../FilePreview.h"
#include <QPlainTextEdit>

class TextPreview : public QPlainTextEdit, public FilePreview {
    public:
        TextPreview();
        bool load(QString path, QMimeType type) override;
        QWidget* widget() override { return this; }
};