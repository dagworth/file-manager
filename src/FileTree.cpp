#include "FileTree.h"
#include <QDir>
#include <QStyledItemDelegate>

using namespace std;

class TallRowDelegate : public QStyledItemDelegate {
    public:
        using QStyledItemDelegate::QStyledItemDelegate;

        QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override {
            QSize size = QStyledItemDelegate::sizeHint(option, index);
            size.setHeight(size.height() * 2);
            return size;
        }
};

FileTree::FileTree(QString path) {
    setItemDelegate(new TallRowDelegate(this));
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
