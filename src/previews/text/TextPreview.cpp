#include "TextPreview.h"
#include <QFile>

TextPreview::TextPreview() {
    setReadOnly(true);
}

bool TextPreview::load(QString path, QMimeType type) {
    if (!type.inherits("text/plain")) return false;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) return false;
    
    setPlainText(QString::fromUtf8(file.read(1024 * 1024))); //only first 1mb
    return true;
}