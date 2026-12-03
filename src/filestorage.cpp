#include "filestorage.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QTextStream>
#include <QDebug>

FileStorage::FileStorage(const QString &aFileName)
    : fileName(aFileName)
{
}

FileStorage::~FileStorage()
{
}

bool FileStorage::load()
{
    return loadFromFile();
}

bool FileStorage::save()
{
    return saveToFile();
}

bool FileStorage::addContact(const Contact &aContact)
{
    contacts.append(aContact);
    return saveToFile();
}

bool FileStorage::removeContact(int aIndex)
{
    if (aIndex < 0 || aIndex >= contacts.size())
        return false;
    contacts.removeAt(aIndex);
    return saveToFile();
}

bool FileStorage::editContact(int aIndex, const Contact &aContact)
{
    if (aIndex < 0 || aIndex >= contacts.size())
        return false;
    contacts[aIndex] = aContact;
    return saveToFile();
}

QList<Contact> FileStorage::getAllContacts() const
{
    return contacts;
}

int FileStorage::getCount() const
{
    return contacts.size();
}

bool FileStorage::loadFromFile()
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Cannot open file for reading:" << fileName;
        contacts.clear();
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    if (error.error != QJsonParseError::NoError)
    {
        qDebug() << "JSON parse error:" << error.errorString();
        contacts.clear();
        return false;
    }

    if (!doc.isArray())
    {
        qDebug() << "JSON is not an array";
        contacts.clear();
        return false;
    }

    contacts.clear();
    QJsonArray array = doc.array();
    for (const QJsonValue &value : array)
    {
        if (value.isObject())
        {
            contacts.append(jsonToContact(value.toObject()));
        }
    }

    qDebug() << "Loaded" << contacts.size() << "contacts from file";
    return true;
}

bool FileStorage::saveToFile()
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qDebug() << "Cannot open file for writing:" << fileName;
        return false;
    }

    QJsonArray array;
    for (const Contact &contact : contacts)
    {
        array.append(contactToJson(contact));
    }

    QJsonDocument doc(array);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    qDebug() << "Saved" << contacts.size() << "contacts to file";
    return true;
}

Contact FileStorage::jsonToContact(const QJsonObject &aObj)
{
    Contact contact;
    contact.setLastName(aObj["lastName"].toString());
    contact.setFirstName(aObj["firstName"].toString());
    contact.setMiddleName(aObj["middleName"].toString());
    contact.setAddress(aObj["address"].toString());
    contact.setBirthDate(aObj["birthDate"].toString());
    contact.setEmail(aObj["email"].toString());

    QJsonArray phonesArray = aObj["phones"].toArray();
    for (const QJsonValue &phone : phonesArray)
    {
        contact.addPhone(phone.toString());
    }

    return contact;
}

QJsonObject FileStorage::contactToJson(const Contact &aContact)
{
    QJsonObject obj;
    obj["lastName"] = aContact.getLastName();
    obj["firstName"] = aContact.getFirstName();
    obj["middleName"] = aContact.getMiddleName();
    obj["address"] = aContact.getAddress();
    obj["birthDate"] = aContact.getBirthDate();
    obj["email"] = aContact.getEmail();

    QJsonArray phonesArray;
    QList<QString> phones = aContact.getPhones();
    for (const QString &phone : phones)
    {
        phonesArray.append(phone);
    }
    obj["phones"] = phonesArray;

    return obj;
}
