#include "test_validator.h"
#include <QTest>
#include <QString>
#include "validator.h"

void TestValidator::validateNameTest()
{
    QVERIFY(Validator::validateName("Ivanov"));
    QVERIFY(Validator::validateName("Petrov"));
    QVERIFY(Validator::validateName("Sidorov"));
    QVERIFY(Validator::validateName("Aleksandr"));
    QVERIFY(Validator::validateName("A1"));
    QVERIFY(Validator::validateName("Ivanov-Sidorov"));
    QVERIFY(Validator::validateName("Aleksandrovich"));
    QVERIFY(Validator::validateName("a"));
    QVERIFY(Validator::validateName("ab"));
}

void TestValidator::validateNameInvalidTest()
{
    QVERIFY(!Validator::validateName("-Ivanov"));
    QVERIFY(!Validator::validateName("Ivanov-"));
    QVERIFY(!Validator::validateName("1vanov"));
    QVERIFY(!Validator::validateName("Ivanov!"));
    QVERIFY(!Validator::validateName(""));
}

void TestValidator::validatePhoneTest()
{
    QVERIFY(Validator::validatePhone("+78121234567"));
    QVERIFY(Validator::validatePhone("88121234567"));
    QVERIFY(Validator::validatePhone("+7(812)1234567"));
    QVERIFY(Validator::validatePhone("8(812)1234567"));
    QVERIFY(Validator::validatePhone("+7(812)123-45-67"));
    QVERIFY(Validator::validatePhone("8(812)123-45-67"));
}

void TestValidator::validatePhoneInvalidTest()
{
    QVERIFY(!Validator::validatePhone("1234567"));
    QVERIFY(!Validator::validatePhone("+712345678901"));
    QVERIFY(!Validator::validatePhone("99999999999"));
    QVERIFY(!Validator::validatePhone(""));
    QVERIFY(!Validator::validatePhone("abc"));
}

void TestValidator::validateEmailTest()
{
    QVERIFY(Validator::validateEmail("user@example.com"));
    QVERIFY(Validator::validateEmail("ivanov@mail.ru"));
    QVERIFY(Validator::validateEmail("test123@gmail.com"));
}

void TestValidator::validateEmailInvalidTest()
{
    QVERIFY(!Validator::validateEmail("userexample.com"));
    QVERIFY(!Validator::validateEmail("@example.com"));
    QVERIFY(!Validator::validateEmail("user@"));
    QVERIFY(!Validator::validateEmail(""));
}

void TestValidator::validateBirthDateTest()
{
    QVERIFY(Validator::validateBirthDate("15.05.1990"));
    QVERIFY(Validator::validateBirthDate("01.01.2000"));
    QVERIFY(Validator::validateBirthDate("29.02.2020"));
    QVERIFY(Validator::validateBirthDate("31.12.1985"));
}

void TestValidator::validateBirthDateInvalidTest()
{
    QVERIFY(!Validator::validateBirthDate("32.01.2000"));
    QVERIFY(!Validator::validateBirthDate("00.01.2000"));
    QVERIFY(!Validator::validateBirthDate("15.13.2000"));
    QVERIFY(!Validator::validateBirthDate("15.00.2000"));
    QVERIFY(!Validator::validateBirthDate("29.02.2021"));
    QVERIFY(!Validator::validateBirthDate("31.04.2000"));
    QVERIFY(!Validator::validateBirthDate("02.02.2030"));
    QVERIFY(!Validator::validateBirthDate("01.01.2026"));
    QVERIFY(!Validator::validateBirthDate(""));
}

void TestValidator::trimAndCleanTest()
{
    QString result = Validator::trimAndClean("  Ivanov  ");
    QCOMPARE(result, QString("Ivanov"));

    result = Validator::trimAndClean("  user @ example.com  ");
    QCOMPARE(result, QString("user@example.com"));

    result = Validator::trimAndClean("  test  ");
    QCOMPARE(result, QString("test"));
}

QTEST_MAIN(TestValidator)

#include "test_validator.moc"
