#include "phonebook.h"
#include <algorithm>
#include <QDebug>

Phonebook::Phonebook(Storage *aStorage)
    : storage(aStorage)
    , fieldCount(7)
{
    if (storage)
        storage->load();
}

Phonebook::~Phonebook()
{
}

bool Phonebook::addContact(const QString &aLastName, const QString &aFirstName,
                           const QString &aMiddleName, const QString &aAddress,
                           const QString &aBirthDate, const QString &aEmail,
                           const QString &aPhone)
{
    // Валидация обязательных полей
    QString lastName = Validator::trimAndClean(aLastName);
    QString firstName = Validator::trimAndClean(aFirstName);
    QString middleName = Validator::trimAndClean(aMiddleName);
    QString address = Validator::trimAndClean(aAddress);
    QString birthDate = Validator::trimAndClean(aBirthDate);
    QString email = Validator::trimAndClean(aEmail);

    if (lastName.isEmpty() || firstName.isEmpty() || email.isEmpty() || aPhone.isEmpty())
    {
        qDebug() << "Error: Name and email and phone are required!";
        return false;
    }

    if (!Validator::validateName(lastName))
    {
        qDebug() << "Error: Invalid last name format:" << lastName;
        return false;
    }

    if (!Validator::validateName(firstName))
    {
        qDebug() << "Error: Invalid first name format:" << firstName;
        return false;
    }

    if (!middleName.isEmpty() && !Validator::validateName(middleName))
    {
        qDebug() << "Error: Invalid middle name format:" << middleName;
        return false;
    }

    if (!birthDate.isEmpty() && !Validator::validateBirthDate(birthDate))
    {
        qDebug() << "Error: Invalid birth date:" << birthDate;
        return false;
    }

    if (!Validator::validateEmail(email))
    {
        qDebug() << "Error: Invalid email format:" << email;
        return false;
    }

    if (!Validator::validatePhone(aPhone))
    {
        qDebug() << "Error: Invalid phone format:" << aPhone;
        return false;
    }

    Contact contact(lastName, firstName, middleName, address,
                    birthDate, email, aPhone, QString(), QString());

    return storage->addContact(contact);
}

bool Phonebook::removeContact(int aIndex)
{
    if (aIndex < 0 || aIndex >= storage->getCount())
        return false;
    return storage->removeContact(aIndex);
}

bool Phonebook::editContact(int aIndex, const QString &aLastName, const QString &aFirstName,
                            const QString &aMiddleName, const QString &aAddress,
                            const QString &aBirthDate, const QString &aEmail,
                            const QList<QString> &aPhones)
{
    if (aIndex < 0 || aIndex >= storage->getCount())
        return false;

    QString lastName = Validator::trimAndClean(aLastName);
    QString firstName = Validator::trimAndClean(aFirstName);
    QString middleName = Validator::trimAndClean(aMiddleName);
    QString address = Validator::trimAndClean(aAddress);
    QString birthDate = Validator::trimAndClean(aBirthDate);
    QString email = Validator::trimAndClean(aEmail);

    if (lastName.isEmpty() || firstName.isEmpty() || email.isEmpty())
    {
        qDebug() << "Error: Name and email are required!";
        return false;
    }

    if (!Validator::validateName(lastName) || !Validator::validateName(firstName) ||
        (!middleName.isEmpty() && !Validator::validateName(middleName)))
    {
        qDebug() << "Error: Invalid name format!";
        return false;
    }

    if (!birthDate.isEmpty() && !Validator::validateBirthDate(birthDate))
    {
        qDebug() << "Error: Invalid birth date!";
        return false;
    }

    if (!Validator::validateEmail(email))
    {
        qDebug() << "Error: Invalid email!";
        return false;
    }

    // Проверяем все телефоны
    for (const QString &phone : aPhones)
    {
        if (!Validator::validatePhone(phone))
        {
            qDebug() << "Error: Invalid phone format:" << phone;
            return false;
        }
    }

    Contact contact;
    contact.setLastName(lastName);
    contact.setFirstName(firstName);
    contact.setMiddleName(middleName);
    contact.setAddress(address);
    contact.setBirthDate(birthDate);
    contact.setEmail(email);
    contact.setPhones(aPhones);

    return storage->editContact(aIndex, contact);
}

QList<Contact> Phonebook::searchByName(const QString &aName) const
{
    return searchByField("name", aName);
}

QList<Contact> Phonebook::searchByEmail(const QString &aEmail) const
{
    QList<Contact> result;
    QList<Contact> all = storage->getAllContacts();
    for (const Contact &contact : all)
    {
        if (contact.getEmail().toLower().contains(aEmail.toLower()))
            result.append(contact);
    }
    return result;
}

QList<Contact> Phonebook::searchByPhone(const QString &aPhone) const
{
    QList<Contact> result;
    QList<Contact> all = storage->getAllContacts();
    for (const Contact &contact : all)
    {
        QList<QString> phones = contact.getPhones();
        for (const QString &phone : phones)
        {
            if (phone.contains(aPhone))
            {
                result.append(contact);
                break;
            }
        }
    }
    return result;
}

QList<Contact> Phonebook::searchByField(const QString &aField, const QString &aValue) const
{
    QList<Contact> result;
    QList<Contact> all = storage->getAllContacts();

    for (const Contact &contact : all)
    {
        bool found = false;
        if (aField == "name")
            found = contact.getLastName().toLower().contains(aValue.toLower()) ||
                    contact.getFirstName().toLower().contains(aValue.toLower());
        else if (aField == "last_name")
            found = contact.getLastName().toLower().contains(aValue.toLower());
        else if (aField == "first_name")
            found = contact.getFirstName().toLower().contains(aValue.toLower());
        else if (aField == "middle_name")
            found = contact.getMiddleName().toLower().contains(aValue.toLower());
        else if (aField == "email")
            found = contact.getEmail().toLower().contains(aValue.toLower());
        else if (aField == "phone")
        {
            QList<QString> phones = contact.getPhones();
            for (const QString &phone : phones)
            {
                if (phone.contains(aValue))
                {
                    found = true;
                    break;
                }
            }
        }
        else if (aField == "address")
            found = contact.getAddress().toLower().contains(aValue.toLower());
        else if (aField == "birth_date")
            found = contact.getBirthDate().contains(aValue);

        if (found)
            result.append(contact);
    }
    return result;
}

QList<Contact> Phonebook::getSortedByField(int aFieldIndex) const
{
    QList<Contact> list = storage->getAllContacts();
    QList<Contact> sorted = list;

    if (aFieldIndex == 0) // Фамилия
        std::sort(sorted.begin(), sorted.end(), [](const Contact &a, const Contact &b) {
            return a.getLastName() < b.getLastName();
        });
    else if (aFieldIndex == 1) // Имя
        std::sort(sorted.begin(), sorted.end(), [](const Contact &a, const Contact &b) {
            return a.getFirstName() < b.getFirstName();
        });
    else if (aFieldIndex == 2) // Отчество
        std::sort(sorted.begin(), sorted.end(), [](const Contact &a, const Contact &b) {
            return a.getMiddleName() < b.getMiddleName();
        });
    else if (aFieldIndex == 3) // Телефон
        std::sort(sorted.begin(), sorted.end(), [](const Contact &a, const Contact &b) {
            QString pa = a.getPhones().isEmpty() ? QString() : a.getPhones().first();
            QString pb = b.getPhones().isEmpty() ? QString() : b.getPhones().first();
            return pa < pb;
        });
    else if (aFieldIndex == 4) // Email
        std::sort(sorted.begin(), sorted.end(), [](const Contact &a, const Contact &b) {
            return a.getEmail() < b.getEmail();
        });

    return sorted;
}

QList<Contact> Phonebook::getAllContacts() const
{
    return storage->getAllContacts();
}

int Phonebook::getCount() const
{
    return storage->getCount();
}
