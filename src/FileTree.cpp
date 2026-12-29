#include "FileTree.h"
#include <QDir>

using namespace std;

FileTree::FileTree(QString path) {
    const QDir dir(path);
    addItems(dir.entryList(
        QDir::AllEntries | QDir::System | QDir::NoDotAndDotDot,
        QDir::Name | QDir::DirsFirst | QDir::IgnoreCase));
}