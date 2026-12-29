#include <QApplication>
#include <QVBoxLayout>

#include "FileTree.h"
#include "Preview.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    const QStringList args = app.arguments();
    const QString path = args.size() == 1 ? args.at(0) : args.at(1);

    QWidget window;

    auto layout = new QVBoxLayout(&window);
    layout->addWidget(new FileTree(path), 1);
    layout->addWidget(new Preview, 1);
    window.show();

    return app.exec();
}
