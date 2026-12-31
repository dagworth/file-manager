#include "keybinds.h"
#include <QFileInfo>
#include <QMessageBox>
#include <QShortcut>

bool half_fullscreen = false;
bool fullscreen = false;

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

    auto updatePreview = [=] {
        tree->setVisible(!half_fullscreen);
        window->setWindowState(window->windowState().setFlag(Qt::WindowFullScreen, fullscreen));
        
        open_dir->setEnabled(!half_fullscreen);
        exit_dir->setEnabled(!half_fullscreen);

        if (half_fullscreen) preview->currentWidget()->setFocus();
        else tree->setFocus();
    };

    auto half_preview = new QShortcut(Qt::Key_F, window);
    half_preview->setAutoRepeat(false);
    QObject::connect(half_preview, &QShortcut::activated, window, [=] {
        half_fullscreen = !half_fullscreen;
        fullscreen = false;
        updatePreview();
    });

    auto full_preview = new QShortcut(Qt::SHIFT | Qt::Key_F, window);
    full_preview->setAutoRepeat(false);
    QObject::connect(full_preview, &QShortcut::activated, window, [=] {
        fullscreen = !fullscreen;
        half_fullscreen = fullscreen;
        updatePreview();
    });

    auto unselect = new QShortcut(Qt::Key_Escape, window);
    unselect->setAutoRepeat(false);
    QObject::connect(unselect, &QShortcut::activated, window, [=] {
        if (half_fullscreen) {
            half_fullscreen = false;
            fullscreen = false;
            updatePreview();
        }
        else tree->clearSelection();
    });
}
