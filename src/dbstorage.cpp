#include "dbstorage.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QDebug>

DbStorage::DbStorage(const QString &aHost, int aPort,
                     const QString &aDatabase, const QString &aUser,
                     const QString &aPassword)
    : host(aHost), port(aPort), database(aDatabase),
      user(aUser), password(aPassword)
{
}

DbStorage::~DbStorage()
{
    disconnectDb();
}

bool DbStorage::connectDb()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName(host);
    db.setPort(port);
    db.setDatabaseName(database);
    db.setUserName(user);
    db.setPassword(password);

    if (!db.open())
    {
        qDebug() << "DB Error:" << db.lastError().text();
        return false;
    }
    return true;
}

bool DbStorage::disconnectDb()
{
    QSqlDatabase db = QSqlDatabase::database();
    if (db.isOpen())
    {
        db.close();
    }
    return true;
}

bool DbStorage::execQuery(const QString &aQuery)
{
    QSqlQuery query(aQuery);
    if (query.lastError().isValid())
    {
        qDebug() << "Query Error:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DbStorage::load()
{
    contacts.clear();
    if (!connectDb())
        return false;

    // Создаём таблицу если нет
    QString createTable = "CREATE TABLE IF NOT EXISTS contacts ("
                          "id SERIAL PRIMARY KEY, "
                          "last_name VARCHAR(100), "
                          "first_name VARCHAR(100), "
                          "middle_name VARCHAR(100), "
                          "address VARCHAR(200), "
                          "birth_date VARCHAR(20), "
                          "email VARCHAR(100), "
                          "phones TEXT)";
    if (!execQuery(createTable))
    {
        disconnectDb();
        return false;
    }

    QSqlQuery query("SELECT * FROM contacts ORDER BY id");
    while (query.next())
    {
        Contact c;
        c.setLastName(query.value("last_name").toString());
        c.setFirstName(query.value("first_name").toString());
        c.setMiddleName(query.value("middle_name").toString());
        c.setAddress(query.value("address").toString());
        c.setBirthDate(query.value("birth_date").toString());
        c.setEmail(query.value("email").toString());
        QStringList phones = query.value("phones").toString().split(';');
        for (const QString &p : phones)
        {
            if (!p.isEmpty())
                c.addPhone(p);
        }
        contacts.append(c);
    }

    disconnectDb();
    return true;
}

bool DbStorage::save()
{
    if (!connectDb())
        return false;

    // Удаляем все записи и вставляем заново
    execQuery("DELETE FROM contacts");

    for (int i = 0; i < contacts.size(); i++)
    {
        const Contact &c = contacts[i];
        QString phonesStr;
        for (int j = 0; j < c.getPhones().size(); j++)
        {
            if (j > 0) phonesStr += ";";
            phonesStr += c.getPhones()[j];
        }

        QString q = "INSERT INTO contacts (last_name, first_name, middle_name, "
                    "address, birth_date, email, phones) "
                    "VALUES ('" + c.getLastName().replace("'", "''") + "', "
                    "'"+ c.getFirstName().replace("'", "''") + "', "
                    "'"+ c.getMiddleName().replace("'", "''") + "', "
                    "'"+ c.getAddress().replace("'", "''") + "', "
                    "'"+ c.getBirthDate().replace("'", "''") + "', "
                    "'"+ c.getEmail().replace("'", "''") + "', "
                    "'"+ phonesStr.replace("'", "''") + "')";
        if (!execQuery(q))
        {
            disconnectDb();
            return false;
        }
    }

    disconnectDb();
    return true;
}

bool DbStorage::addContact(const Contact &aContact)
{
    contacts.append(aContact);
    return true;
}

bool DbStorage::removeContact(int aIndex)
{
    if (aIndex < 0 || aIndex >= contacts.size())
        return false;
    contacts.removeAt(aIndex);
    return true;
}

bool DbStorage::editContact(int aIndex, const Contact &aContact)
{
    if (aIndex < 0 || aIndex >= contacts.size())
        return false;
    contacts[aIndex] = aContact;
    return true;
}

QList<Contact> DbStorage::getAllContacts() const
{
    return contacts;
}

int DbStorage::getCount() const
{
    return contacts.size();
}
