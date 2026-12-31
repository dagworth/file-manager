#include <QApplication>
#include <QVBoxLayout>

#include "FileTree.h"
#include "Preview.h"
#include "keybinds.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    const QStringList args = app.arguments();
    const QString path = args.size() == 1 ? args.at(0) : args.at(1);

    QWidget window;
    window.setAttribute(Qt::WA_TranslucentBackground);
    window.setAttribute(Qt::WA_NoSystemBackground, false);
    window.setPalette(QColor(30, 30, 30, 100));

    auto tree = new FileTree(path);
    auto preview = new Preview;

    auto layout = new QVBoxLayout(&window);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(tree, 1);
    layout->addWidget(preview, 1);

    QObject::connect(tree, &QListWidget::itemSelectionChanged, preview, [=] {
        preview->showFile(tree->getPathFromItem(tree->selectedItems().value(0)));
    });

    connectKeybinds(&window, tree, preview);

    window.show();

    return app.exec();
}