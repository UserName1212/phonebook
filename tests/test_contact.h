#ifndef TESTCONTACT_H
#define TESTCONTACT_H

#include <QTest>
#include <QString>
#include "contact.h"

class TestContact : public QObject
{
    Q_OBJECT

private slots:
    void defaultConstructorTest();
    fullConstructorTest();
    settersAndGetTest();
    phonesTest();
    toStringTest();
};

#endif // TESTCONTACT_H
