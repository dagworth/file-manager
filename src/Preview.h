#pragma once

#include "previews/FilePreview.h"
#include <QStackedWidget>

class Preview : public QStackedWidget {
    public:
        Preview();
        void showFile(QString path);
    private:
        QWidget* empty;
        QList<FilePreview*> previews;
        void addPreview(FilePreview* preview);
};