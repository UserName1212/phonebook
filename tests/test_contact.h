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
    void fullConstructorTest();
    void settersAndGetTest();
    void phonesTest();
    void toStringTest();
};

#endif // TESTCONTACT_H
