#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <QString>
#include <QRegularExpression>

class Validator
{
public:
    static bool validateName(const QString &aName);
    static bool validatePhone(const QString &aPhone);
    static bool validateEmail(const QString &aEmail);
    static bool validateBirthDate(const QString &aDate);
    static QString trimAndClean(const QString &aStr);
};

#endif // VALIDATOR_H
