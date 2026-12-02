#include "validator.h"
#include <QRegularExpression>
#include <QDate>

QString Validator::trimAndClean(const QString &aStr)
{
    QString result = aStr.trimmed();
    // Удаляем пробелы перед и после @ в email
    int atIndex = result.indexOf('@');
    if (atIndex > 0)
    {
        QString before = result.left(atIndex).trimmed();
        QString after = result.mid(atIndex + 1).trimmed();
        result = before + "@" + after;
    }
    return result;
}

bool Validator::validateName(const QString &aName)
{
    // Должно начинаться с буквы, содержать буквы, цифры, дефис, пробел
    // Не может начинаться или заканчиваться на дефис
    // Однобуквенное имя: только буква
    // Многобуквенное: буква в начале, буква или цифра в конце, середина - буквы/цифры/дефис/пробел
    QRegularExpression re1("^[A-Za-zА-Яа-яЁёЁё]$");
    QRegularExpression re2("^[A-Za-zА-Яа-яЁёЁё][A-Za-zА-Яа-яЁёЁё0-9\\- ]*[A-Za-zА-Яа-яЁёЁё0-9]$");
    QRegularExpressionMatch match1 = re1.match(aName);
    QRegularExpressionMatch match2 = re2.match(aName);
    if (!match1.hasMatch() && !match2.hasMatch())
        return false;
    // Не может начинаться или заканчиваться на дефис
    if (aName.startsWith('-') || aName.endsWith('-'))
        return false;
    // Длина хотя бы 1 символ
    if (aName.length() < 1)
        return false;
    return true;
}

bool Validator::validatePhone(const QString &aPhone)
{
    // Варианты:
    // +78121234567, 88121234567 (11 цифр)
    // +7(812)1234567, 8(812)1234567 (11 цифр)
    // +7(812)123-45-67, 8(812)123-45-67 (11 цифр)
    // Формат: [8|+7][(XXX)]XXX-XX-XX или [8|+7]XXXXXXXXXX

    // Сначала уберём все не-цифры и проверим
    QString digits;
    for (int i = 0; i < aPhone.length(); i++)
    {
        if (aPhone[i].isDigit())
            digits += aPhone[i];
    }

    // Должно быть 11 цифр, начинаться на 7 или 8
    if (digits.length() != 11)
        return false;
    if (digits[0] != '7' && digits[0] != '8')
        return false;

    // Теперь проверяем формат строки
    // Формат 1: +7XXXXXXXXXX или 8XXXXXXXXXX (без скобок и дефисов)
    QRegularExpression re1("^\\+?7\\d{10}$");
    QRegularExpressionMatch match1 = re1.match(aPhone);
    if (match1.hasMatch())
        return true;
    QRegularExpression re1b("^8\\d{10}$");
    QRegularExpressionMatch match1b = re1b.match(aPhone);
    if (match1b.hasMatch())
        return true;

    // Формат 2: 8(XXX)XXXXXXX или +7(XXX)XXXXXXX (со скобками, без дефисов)
    QRegularExpression re2("^\\+?7\\(\\d{3}\\)\\d{7}$");
    QRegularExpressionMatch match2 = re2.match(aPhone);
    if (match2.hasMatch())
        return true;
    QRegularExpression re2b("^8\\(\\d{3}\\)\\d{7}$");
    QRegularExpressionMatch match2b = re2b.match(aPhone);
    if (match2b.hasMatch())
        return true;

    // Формат 3: 8(XXX)XXX-XX-XX или +7(XXX)XXX-XX-XX (со скобками и дефисами)
    QRegularExpression re3("^\\+?7\\(\\d{3}\\)\\d{3}-\\d{2}-\\d{2}$");
    QRegularExpressionMatch match3 = re3.match(aPhone);
    if (match3.hasMatch())
        return true;
    QRegularExpression re3b("^8\\(\\d{3}\\)\\d{3}-\\d{2}-\\d{2}$");
    QRegularExpressionMatch match3b = re3b.match(aPhone);
    if (match3b.hasMatch())
        return true;

    return false;
}

bool Validator::validateEmail(const QString &aEmail)
{
    // Имя пользователя: латинские буквы и цифры
    // @
    // Домен: латинские буквы и цифры
    QRegularExpression re("^[A-Za-z0-9]+@[A-Za-z0-9]+\\.[A-Za-z0-9]+$");
    QRegularExpressionMatch match = re.match(aEmail);
    return match.hasMatch();
}

bool Validator::validateBirthDate(const QString &aDate)
{
    // Формат: DD.MM.YYYY
    QRegularExpression re("^\\d{2}\\.\\d{2}\\.\\d{4}$");
    QRegularExpressionMatch match = re.match(aDate);
    if (!match.hasMatch())
        return false;

    QStringList parts = aDate.split('.');
    int day = parts[0].toInt();
    int month = parts[1].toInt();
    int year = parts[2].toInt();

    if (month < 1 || month > 12)
        return false;
    if (day < 1)
        return false;

    // Проверка дней в месяце
    int maxDays;
    switch (month)
    {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            maxDays = 31; break;
        case 4: case 6: case 9: case 11:
            maxDays = 30; break;
        case 2:
            // Високосный год
            if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
                maxDays = 29;
            else
                maxDays = 28;
            break;
        default:
            return false;
    }

    if (day > maxDays)
        return false;

    // Дата должна быть меньше текущей
    QDate birthDate(year, month, day);
    QDate today = QDate::currentDate();
    if (!birthDate.isValid())
        return false;
    if (birthDate >= today)
        return false;

    return true;
}
