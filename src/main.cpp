#include <QApplication>
#include <QDir>
#include <QListWidget>
#include <iostream>

using namespace std;

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    const QStringList args = app.arguments();
    const QString path = args.size() == 1 ? args.at(0) : args.at(1);
    const QDir dir(path);

    QListWidget list;
    list.addItems(dir.entryList(
        QDir::AllEntries | QDir::System | QDir::NoDotAndDotDot,
        QDir::Name | QDir::DirsFirst | QDir::IgnoreCase));
    list.show();
    return app.exec();
}