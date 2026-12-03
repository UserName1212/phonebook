#include <QApplication>
#include "phonebook.h"
#include "filestorage.h"
#include "dbstorage.h"
#include "mainwindow.h"
#include <QCommandLineParser>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Парсим командную строку
    QCommandLineParser parser;
    parser.addOption(QCommandLineOption("db", "Use PostgreSQL database storage"));
    parser.process(app);

    Storage *storage = nullptr;

    if (parser.isSet("db"))
    {
        storage = new DbStorage("localhost", 5432, "phonebook",
                               "phonebook", "phonebook123");
    }
    else
    {
        storage = new FileStorage("contacts.json");
    }

    MainWindow window(storage);
    window.show();

    int result = app.exec();

    delete storage;
    return result;
}
