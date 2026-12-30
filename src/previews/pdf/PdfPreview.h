#pragma once

#include "../FilePreview.h"
#include <QPdfDocument>
#include <QPdfView>

class PdfPreview : public QPdfView, public FilePreview {
    public:
        PdfPreview();
        bool load(QString path, QMimeType type) override;
        QWidget* widget() override { return this; }
    private:
        QPdfDocument* pdf;
};