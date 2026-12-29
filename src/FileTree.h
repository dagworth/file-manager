#pragma once

#include <QListWidget>

class FileTree : public QListWidget {
    public:
        FileTree(QString path);
};
