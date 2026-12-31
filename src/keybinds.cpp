#include "keybinds.h"
#include <QFileInfo>
#include <QMessageBox>
#include <QShortcut>

void connectKeybinds(QWidget *window, FileTree *tree, Preview *preview) {
    auto open_dir = new QShortcut(Qt::Key_E, window);
    open_dir->setAutoRepeat(false);
    QObject::connect(open_dir, &QShortcut::activated, window, [=] {
        QString path = tree->getPathFromItem(tree->selectedItems().value(0)); //tries the selected first
        if (!tree->isFolderFromPath(path)) path = tree->getPathFromItem(tree->hoveredItem());
        if (!tree->isFolderFromPath(path)) return;

        const QFileInfo info(path);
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

    auto setAppPreview = [=](bool big) {
        tree->setVisible(!big);
        
        //dont let these work while preview
        open_dir->setEnabled(!big);
        exit_dir->setEnabled(!big);

        if (big) preview->currentWidget()->setFocus();

        else tree->setFocus();
    };

    auto big_preview = new QShortcut(Qt::Key_F, window);
    big_preview->setAutoRepeat(false);
    QObject::connect(big_preview, &QShortcut::activated, window, [=] {
        setAppPreview(!tree->isHidden());
    });

    auto unselect = new QShortcut(Qt::Key_Escape, window);
    unselect->setAutoRepeat(false);
    QObject::connect(unselect, &QShortcut::activated, window, [=] {
        if (tree->isHidden()) setAppPreview(false);
        else tree->clearSelection();
    });
}