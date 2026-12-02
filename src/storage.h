#ifndef STORAGE_H
#define STORAGE_H

#include "contact.h"
#include <QList>
#include <QString>

class Storage
{
public:
    virtual ~Storage() {}
    virtual bool load() = 0;
    virtual bool save() = 0;
    virtual bool addContact(const Contact &aContact) = 0;
    virtual bool removeContact(int aIndex) = 0;
    virtual bool editContact(int aIndex, const Contact &aContact) = 0;
    virtual QList<Contact> getAllContacts() const = 0;
    virtual int getCount() const = 0;
};

#endif // STORAGE_H
