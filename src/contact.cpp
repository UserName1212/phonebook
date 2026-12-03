#include "contact.h"
#include <QCoreApplication>

Contact::Contact()
{
}

Contact::Contact(const QString &aLastName, const QString &aFirstName,
                 const QString &aMiddleName, const QString &aAddress,
                 const QString &aBirthDate, const QString &aEmail,
                 const QString &aWorkPhone, const QString &aHomePhone,
                 const QString &aOfficePhone)
{
    lastName = aLastName;
    firstName = aFirstName;
    middleName = aMiddleName;
    address = aAddress;
    birthDate = aBirthDate;
    email = aEmail;

    if (!aWorkPhone.isEmpty())
        phones.append(aWorkPhone);
    if (!aHomePhone.isEmpty())
        phones.append(aHomePhone);
    if (!aOfficePhone.isEmpty())
        phones.append(aOfficePhone);
}

QString Contact::getLastName() const
{
    return lastName;
}

void Contact::setLastName(const QString &aLastName)
{
    lastName = aLastName;
}

QString Contact::getFirstName() const
{
    return firstName;
}

void Contact::setFirstName(const QString &aFirstName)
{
    firstName = aFirstName;
}

QString Contact::getMiddleName() const
{
    return middleName;
}

void Contact::setMiddleName(const QString &aMiddleName)
{
    middleName = aMiddleName;
}

QString Contact::getAddress() const
{
    return address;
}

void Contact::setAddress(const QString &aAddress)
{
    address = aAddress;
}

QString Contact::getBirthDate() const
{
    return birthDate;
}

void Contact::setBirthDate(const QString &aBirthDate)
{
    birthDate = aBirthDate;
}

QString Contact::getEmail() const
{
    return email;
}

void Contact::setEmail(const QString &aEmail)
{
    email = aEmail;
}

QList<QString> Contact::getPhones() const
{
    return phones;
}

void Contact::setPhones(const QList<QString> &aPhones)
{
    phones = aPhones;
}

void Contact::addPhone(const QString &aPhone)
{
    phones.append(aPhone);
}

void Contact::removePhone(int aIndex)
{
    if (aIndex >= 0 && aIndex < phones.size())
        phones.removeAt(aIndex);
}

QString Contact::getPhoneByType(int aType) const
{
    if (aType >= 0 && aType < phones.size())
        return phones[aType];
    return QString();
}

void Contact::setPhoneByType(int aType, const QString &aPhone)
{
    if (aType >= 0 && aType < phones.size())
        phones[aType] = aPhone;
}

QString Contact::toString() const
{
    QString result;
    result += "LastName: " + lastName + "\n";
    result += "FirstName: " + firstName + "\n";
    result += "MiddleName: " + middleName + "\n";
    result += "Address: " + address + "\n";
    result += "BirthDate: " + birthDate + "\n";
    result += "Email: " + email + "\n";
    result += "Phones:\n";
    for (int i = 0; i < phones.size(); i++)
    {
        result += "  [" + QString::number(i + 1) + "] " + phones[i] + "\n";
    }
    return result;
}
