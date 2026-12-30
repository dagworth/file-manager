#include "ImagePreview.h"
#include <QImageReader>
#include <QPainter>

bool ImagePreview::load(QString path, QMimeType type) {
    if (!type.inherits("image/png") && !type.inherits("image/jpeg")) return false;

    QImageReader reader(path);
    image = QPixmap::fromImage(reader.read());

    if(!image.isNull()){
        update();
        return true;
    }
    
    return false;
}

void ImagePreview::paintEvent(QPaintEvent*) {
    if (image.isNull()) return;

    QSize fit = image.size();
    if (fit.width() > width() || fit.height() > height()) fit.scale(size(), Qt::KeepAspectRatio);

    QRect area(QPoint(0, 0), fit);
    area.moveCenter(rect().center());

    const QPixmap scaled = image.scaled(fit * devicePixelRatio(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QPainter(this).drawPixmap(area, scaled);
}