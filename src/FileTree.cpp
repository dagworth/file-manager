#include "FileTree.h"
#include <QDir>

using namespace std;

FileTree::FileTree(QString path) {
    openFolder(path);
}

void FileTree::openFolder(QString path) {
    currentPath = path;
    clear();
    const QDir dir(currentPath);
    addItems(dir.entryList(
        QDir::AllEntries | QDir::System | QDir::NoDotAndDotDot,
        QDir::Name | QDir::DirsFirst | QDir::IgnoreCase));
}

QListWidgetItem* FileTree::hoveredItem() {
    if (!viewport()->underMouse()) return nullptr;

    return itemAt(viewport()->mapFromGlobal(QCursor::pos()));
}

QString FileTree::getPathFromName(QString name) {
    return QDir(currentPath).filePath(name);
}

QString FileTree::getCurrentParentPath() {
    return QFileInfo(QDir(currentPath).absolutePath()).path();
}

bool FileTree::isFolderFromPath(QString path) {
    return item && QFileInfo(path).isDir();
}
