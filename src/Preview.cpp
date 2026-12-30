#include "Preview.h"
#include "previews/ImagePreview.h"
#include "previews/TextPreview.h"

#include <QFileInfo>
#include <QMimeDatabase>

Preview::Preview() {
    empty = new QWidget;
    addWidget(empty);

    addPreview(new ImagePreview);
    addPreview(new TextPreview);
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