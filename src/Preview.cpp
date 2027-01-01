#include "Preview.h"
#include "previews/image/ImagePreview.h"
#include "previews/pdf/PdfPreview.h"
#include "previews/text/TextPreview.h"
#include "previews/video/VideoPreview.h"

#include <QFileInfo>
#include <QLabel>
#include <QMimeDatabase>

Preview::Preview() {
    auto label = new QLabel("no preview");
    label->setAlignment(Qt::AlignCenter);
    empty = label;
    addWidget(empty);

    addPreview(new ImagePreview);
    addPreview(new PdfPreview);
    addPreview(new TextPreview);
    addPreview(new VideoPreview);
}

void Preview::addPreview(FilePreview* preview) {
    previews.append(preview);
    addWidget(preview->widget());
}

void Preview::showFile(QString path) {
    setCurrentWidget(empty);

    const QFileInfo info(path);
    if (!info.isFile() || !info.isReadable()) return;

    const QMimeType file_type = QMimeDatabase().mimeTypeForFile(path);

    for (FilePreview* preview : previews) {
        if (preview->load(path, file_type)) {
            setCurrentWidget(preview->widget());
            break;
        }
    }
}