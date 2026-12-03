#ifndef TESTVALIDATOR_H
#define TESTVALIDATOR_H

#include <QTest>
#include <QString>
#include "validator.h"

class TestValidator : public QObject
{
    Q_OBJECT

private slots:
    void validateNameTest();
    void validateNameInvalidTest();
    void validatePhoneTest();
    void validatePhoneInvalidTest();
    void validateEmailTest();
    void validateEmailInvalidTest();
    void validateBirthDateTest();
    void validateBirthDateInvalidTest();
    void trimAndCleanTest();
};

#endif // TESTVALIDATOR_H
