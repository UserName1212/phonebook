#ifndef PHONEBOOK_H
#define PHONEBOOK_H

#include "contact.h"
#include "storage.h"
#include "validator.h"
#include <QStringList>
#include <QList>

class Phonebook
{
public:
    Phonebook(Storage *aStorage);
    ~Phonebook();

    bool addContact(const QString &aLastName, const QString &aFirstName,
                    const QString &aMiddleName, const QString &aAddress,
                    const QString &aBirthDate, const QString &aEmail,
                    const QString &aPhone);

    bool removeContact(int aIndex);
    bool editContact(int aIndex, const QString &aLastName, const QString &aFirstName,
                     const QString &aMiddleName, const QString &aAddress,
                     const QString &aBirthDate, const QString &aEmail,
                     const QList<QString> &aPhones);

    QList<Contact> searchByName(const QString &aName) const;
    QList<Contact> searchByEmail(const QString &aEmail) const;
    QList<Contact> searchByPhone(const QString &aPhone) const;
    QList<Contact> searchByField(const QString &aField, const QString &aValue) const;

    QList<Contact> getSortedByField(int aFieldIndex) const;

    QList<Contact> getAllContacts() const;
    int getCount() const;

private:
    Storage *storage;
    int fieldCount;
};

#endif // PHONEBOOK_H
