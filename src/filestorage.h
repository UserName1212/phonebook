#ifndef FILESTORAGE_H
#define FILESTORAGE_H

#include "storage.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextStream>
#include <QDebug>

class FileStorage : public Storage
{
public:
    FileStorage(const QString &aFileName);
    ~FileStorage() override;

    bool load() override;
    bool save() override;
    bool addContact(const Contact &aContact) override;
    bool removeContact(int aIndex) override;
    bool editContact(int aIndex, const Contact &aContact) override;
    QList<Contact> getAllContacts() const override;
    int getCount() const override;

private:
    QString fileName;
    QList<Contact> contacts;
    bool loadFromFile();
    bool saveToFile();
    Contact jsonToContact(const QJsonObject &aObj);
    QJsonObject contactToJson(const Contact &aContact);
};

#endif // FILESTORAGE_H
