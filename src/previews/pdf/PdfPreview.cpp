#include "PdfPreview.h"
#include <QScrollBar>

PdfPreview::PdfPreview() : QPdfView(nullptr) {
    pdf = new QPdfDocument(this);
    setDocument(pdf);
    setPageMode(QPdfView::PageMode::MultiPage);
    setZoomMode(QPdfView::ZoomMode::FitToWidth);
}

bool PdfPreview::load(QString path, QMimeType type) {
    if (!type.inherits("application/pdf")) return false;

    if (pdf->load(path) != QPdfDocument::Error::None) return false;
    verticalScrollBar()->setValue(0);
    return true;
}