#include "test_contact.h"
#include <QTest>
#include <QString>
#include "contact.h"

void TestContact::defaultConstructorTest()
{
    Contact contact;
    QVERIFY(contact.getLastName().isEmpty());
    QVERIFY(contact.getFirstName().isEmpty());
    QVERIFY(contact.getMiddleName().isEmpty());
    QVERIFY(contact.getAddress().isEmpty());
    QVERIFY(contact.getBirthDate().isEmpty());
    QVERIFY(contact.getEmail().isEmpty());
    QVERIFY(contact.getPhones().isEmpty());
}

void TestContact::fullConstructorTest()
{
    Contact contact("Иванов", "Иван", "Иванович", "г. Москва",
                    "15.05.1990", "ivanov@mail.ru",
                    "+78121234567", "+79161234567", "+74951234567");

    QCOMPARE(contact.getLastName(), QString("Иванов"));
    QCOMPARE(contact.getFirstName(), QString("Иван"));
    QCOMPARE(contact.getMiddleName(), QString("Иванович"));
    QCOMPARE(contact.getAddress(), QString("г. Москва"));
    QCOMPARE(contact.getBirthDate(), QString("15.05.1990"));
    QCOMPARE(contact.getEmail(), QString("ivanov@mail.ru"));
    QCOMPARE(contact.getPhones().size(), 3);
}

void TestContact::settersAndGetTest()
{
    Contact contact;
    contact.setLastName("Петров");
    contact.setFirstName("Петр");
    contact.setMiddleName("Петрович");
    contact.setAddress("г. Санкт-Петербург");
    contact.setBirthDate("01.01.1985");
    contact.setEmail("petrov@mail.ru");

    QCOMPARE(contact.getLastName(), QString("Петров"));
    QCOMPARE(contact.getFirstName(), QString("Петр"));
    QCOMPARE(contact.getMiddleName(), QString("Петрович"));
    QCOMPARE(contact.getAddress(), QString("г. Санкт-Петербург"));
    QCOMPARE(contact.getBirthDate(), QString("01.01.1985"));
    QCOMPARE(contact.getEmail(), QString("petrov@mail.ru"));
}

void TestContact::phonesTest()
{
    Contact contact;
    contact.addPhone("+78121234567");
    contact.addPhone("+79161234567");

    QCOMPARE(contact.getPhones().size(), 2);
    QCOMPARE(contact.getPhones()[0], QString("+78121234567"));
    QCOMPARE(contact.getPhones()[1], QString("+79161234567"));

    contact.removePhone(0);
    QCOMPARE(contact.getPhones().size(), 1);
    QCOMPARE(contact.getPhones()[0], QString("+79161234567"));

    contact.setPhoneByType(0, "+74951234567");
    QCOMPARE(contact.getPhones()[0], QString("+74951234567"));
}

void TestContact::toStringTest()
{
    Contact contact("Иванов", "Иван", "Иванович", "г. Москва",
                    "15.05.1990", "ivanov@mail.ru", "+78121234567", "", "");

    QString str = contact.toString();
    QVERIFY(str.contains("Фамилия: Иванов"));
    QVERIFY(str.contains("Имя: Иван"));
    QVERIFY(str.contains("Отчество: Иванович"));
    QVERIFY(str.contains("Адрес: г. Москва"));
    QVERIFY(str.contains("Дата рождения: 15.05.1990"));
    QVERIFY(str.contains("Email: ivanov@mail.ru"));
    QVERIFY(str.contains("Телефоны:"));
}

QTEST_MAIN(TestContact)

#include "test_contact.moc"
