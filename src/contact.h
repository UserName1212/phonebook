#ifndef CONTACT_H
#define CONTACT_H

#include <QString>
#include <QList>

class Contact
{
public:
    Contact();
    Contact(const QString &aLastName, const QString &aFirstName,
            const QString &aMiddleName, const QString &aAddress,
            const QString &aBirthDate, const QString &aEmail,
            const QString &aWorkPhone, const QString &aHomePhone,
            const QString &aOfficePhone);

    QString getLastName() const;
    void setLastName(const QString &aLastName);

    QString getFirstName() const;
    void setFirstName(const QString &aFirstName);

    QString getMiddleName() const;
    void setMiddleName(const QString &aMiddleName);

    QString getAddress() const;
    void setAddress(const QString &aAddress);

    QString getBirthDate() const;
    void setBirthDate(const QString &aBirthDate);

    QString getEmail() const;
    void setEmail(const QString &aEmail);

    QList<QString> getPhones() const;
    void setPhones(const QList<QString> &aPhones);

    void addPhone(const QString &aPhone);
    void removePhone(int aIndex);

    QString getPhoneByType(int aType) const;
    void setPhoneByType(int aType, const QString &aPhone);

    QString toString() const;

private:
    QString lastName;
    QString firstName;
    QString middleName;
    QString address;
    QString birthDate;
    QString email;
    QList<QString> phones;
};

#endif // CONTACT_H
