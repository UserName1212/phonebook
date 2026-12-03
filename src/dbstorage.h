#ifndef DBSTORAGE_H
#define DBSTORAGE_H

#include "contact.h"
#include "storage.h"
#include <QList>
#include <QString>

class DbStorage : public Storage
{
public:
    DbStorage(const QString &aHost, int aPort,
              const QString &aDatabase, const QString &aUser,
              const QString &aPassword);
    ~DbStorage() override;

    bool load() override;
    bool save() override;
    bool addContact(const Contact &aContact) override;
    bool removeContact(int aIndex) override;
    bool editContact(int aIndex, const Contact &aContact) override;
    QList<Contact> getAllContacts() const override;
    int getCount() const override;

private:
    QString host;
    int port;
    QString database;
    QString user;
    QString password;
    QList<Contact> contacts;
    bool connectDb();
    bool disconnectDb();
    bool execQuery(const QString &aQuery);
    QString query;
};

#endif // DBSTORAGE_H
