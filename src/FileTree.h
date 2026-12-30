#pragma once

#include <QListWidget>

class FileTree : public QListWidget {
    public:
        FileTree(QString path);
        void openFolder(QString path);
        QListWidgetItem* hoveredItem();
        QString getPathFromItem(QListWidgetItem* item);
        QString getCurrentParentPath();
        bool isFolderFromPath(QString path);
    private:
        QString currentPath;
};
