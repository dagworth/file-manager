#include "FileTree.h"
#include <QDir>

using namespace std;

FileTree::FileTree(QString path) {
    setStyleSheet(
        "QListWidget { font-family: 'Atkinson Hyperlegible'; font-size: 16px; background: transparent; color: white; }"
        "QListWidget::item { height: 25px; }"
    );
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    openFolder(path);
}

void FileTree::openFolder(QString path) {
    currentPath = path;
    clearSelection();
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

QString FileTree::getPathFromItem(QListWidgetItem* item) {
    if (!item) return "";
    return QDir(currentPath).filePath(item->text());
}

QString FileTree::getCurrentParentPath() {
    return QFileInfo(QDir(currentPath).absolutePath()).path();
}

bool FileTree::isFolderFromPath(QString path) {
    return QFileInfo(path).isDir();
}