#include "keybinds.h"
#include <QFileInfo>
#include <QMessageBox>
#include <QShortcut>

void connectKeybinds(QWidget *window, FileTree *tree) {
    auto open_dir = new QShortcut(Qt::Key_E, window);
    open_dir->setAutoRepeat(false);
    QObject::connect(open_dir, &QShortcut::activated, window, [=] {
        QString selected = tree->selectedItems().value(0)->text();
        if(!tree->isFolderFromPath(selected)){ //tries the selected first
            QListWidgetItem* a = tree->hoveredItem();
            if(a != nullptr) selected = a->text();
        }
        if (!tree->isFolderFromPath(selected)) return;

        const QFileInfo info(tree->getPathFromName(selected));
        if (info.isReadable() && info.isExecutable()) tree->openFolder(info.filePath());
        else QMessageBox::warning(window, "a", "no permission");
    });

    auto exit_dir = new QShortcut(Qt::Key_Q, window);
    exit_dir->setAutoRepeat(false);
    QObject::connect(exit_dir, &QShortcut::activated, window, [=] {
        const QFileInfo info(tree->getCurrentParentPath());
        if (info.isReadable() && info.isExecutable()) tree->openFolder(info.filePath());
        else QMessageBox::warning(window, "a", "no permission");
    });

    auto unselect = new QShortcut(Qt::Key_Escape, window);
    unselect->setAutoRepeat(false);
    QObject::connect(unselect, &QShortcut::activated, window, [=] {
        tree->clearSelection();
    });
}
