#include <QCoreApplication>
#include <QDebug>
#include <QTextStream>
#include <QStringList>
#include <QTimer>
#include "contact.h"
#include "validator.h"
#include "filestorage.h"
#include "phonebook.h"

void printMenu()
{
    qDebug() << "\n===== Телефонный справочник =====";
    qDebug() << "1. Добавить контакт";
    qDebug() << "2. Показать все контакты";
    qDebug() << "3. Поиск по фамилии/имени";
    qDebug() << "4. Поиск по email";
    qDebug() << "5. Поиск по телефону";
    qDebug() << "6. Отсортировать по фамилии";
    qDebug() << "7. Отсортировать по имени";
    qDebug() << "8. Редактировать контакт";
    qDebug() << "9. Удалить контакт";
    qDebug() << "0. Выход";
    qDebug() << "=================================";
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // Создаем хранилище в файле
    FileStorage storage("contacts.json");
    Phonebook phonebook(&storage);

    qDebug() << "Приложение запущено";

    int choice;
    do
    {
        printMenu();
        qDebug() << "Выберите действие: ";

        QString input;
        QTextStream in(stdin);
        in >> input;
        choice = input.toInt();

        switch (choice)
        {
        case 1:
        {
            qDebug() << "\n--- Добавление контакта ---";
            qDebug() << "Введите фамилию: ";
            QString lastName;
            in >> lastName;
            qDebug() << "Введите имя: ";
            QString firstName;
            in >> firstName;
            qDebug() << "Введите отчество: ";
            QString middleName;
            in >> middleName;
            qDebug() << "Введите адрес: ";
            QString address;
            in >> address;
            qDebug() << "Введите дату рождения (ДД.ММ.ГГГГ): ";
            QString birthDate;
            in >> birthDate;
            qDebug() << "Введите email: ";
            QString email;
            in >> email;
            qDebug() << "Введите телефон: ";
            QString phone;
            in >> phone;

            if (phonebook.addContact(lastName, firstName, middleName,
                                     address, birthDate, email, phone))
            {
                qDebug() << "Контакт успешно добавлен!";
            }
            else
            {
                qDebug() << "Ошибка при добавлении контакта!";
            }
            break;
        }
        case 2:
        {
            qDebug() << "\n--- Все контакты ---";
            QList<Contact> contacts = phonebook.getAllContacts();
            if (contacts.isEmpty())
            {
                qDebug() << "Контактов нет.";
            }
            else
            {
                for (int i = 0; i < contacts.size(); i++)
                {
                    qDebug() << "\n[Контакт #" << i + 1 << "]";
                    qDebug() << contacts[i].toString();
                }
            }
            break;
        }
        case 3:
        {
            qDebug() << "\n--- Поиск по фамилии/имени ---";
            qDebug() << "Введите фамилию или имя: ";
            QString name;
            in >> name;
            QList<Contact> results = phonebook.searchByName(name);
            if (results.isEmpty())
            {
                qDebug() << "Ничего не найдено.";
            }
            else
            {
                qDebug() << "Найдено:" << results.size() << "контактов:";
                for (int i = 0; i < results.size(); i++)
                {
                    qDebug() << "\n[Контакт #" << i + 1 << "]";
                    qDebug() << results[i].toString();
                }
            }
            break;
        }
        case 4:
        {
            qDebug() << "\n--- Поиск по email ---";
            qDebug() << "Введите email: ";
            QString email;
            in >> email;
            QList<Contact> results = phonebook.searchByEmail(email);
            if (results.isEmpty())
            {
                qDebug() << "Ничего не найдено.";
            }
            else
            {
                qDebug() << "Найдено:" << results.size() << "контактов:";
                for (int i = 0; i < results.size(); i++)
                {
                    qDebug() << "\n[Контакт #" << i + 1 << "]";
                    qDebug() << results[i].toString();
                }
            }
            break;
        }
        case 5:
        {
            qDebug() << "\n--- Поиск по телефону ---";
            qDebug() << "Введите номер телефона: ";
            QString phone;
            in >> phone;
            QList<Contact> results = phonebook.searchByPhone(phone);
            if (results.isEmpty())
            {
                qDebug() << "Ничего не найдено.";
            }
            else
            {
                qDebug() << "Найдено:" << results.size() << "контактов:";
                for (int i = 0; i < results.size(); i++)
                {
                    qDebug() << "\n[Контакт #" << i + 1 << "]";
                    qDebug() << results[i].toString();
                }
            }
            break;
        }
        case 6:
        {
            qDebug() << "\n--- Сортировка по фамилии ---";
            QList<Contact> sorted = phonebook.getSortedByField(0);
            for (int i = 0; i < sorted.size(); i++)
            {
                qDebug() << (i + 1) << sorted[i].getLastName() << sorted[i].getFirstName();
            }
            break;
        }
        case 7:
        {
            qDebug() << "\n--- Сортировка по имени ---";
            QList<Contact> sorted = phonebook.getSortedByField(1);
            for (int i = 0; i < sorted.size(); i++)
            {
                qDebug() << (i + 1) << sorted[i].getLastName() << sorted[i].getFirstName();
            }
            break;
        }
        case 8:
        {
            qDebug() << "\n--- Редактирование контакта ---";
            qDebug() << "Введите номер контакта (начиная с 1): ";
            int index;
            in >> index;
            index--; // переводим в 0-based

            qDebug() << "Введите новую фамилию: ";
            QString lastName;
            in >> lastName;
            qDebug() << "Введите новое имя: ";
            QString firstName;
            in >> firstName;
            qDebug() << "Введите новое отчество: ";
            QString middleName;
            in >> middleName;
            qDebug() << "Введите новый адрес: ";
            QString address;
            in >> address;
            qDebug() << "Введите новую дату рождения (ДД.ММ.ГГГГ): ";
            QString birthDate;
            in >> birthDate;
            qDebug() << "Введите новый email: ";
            QString email;
            in >> email;

            QList<QString> phones;
            qDebug() << "Введите количество телефонов: ";
            int phoneCount;
            in >> phoneCount;
            for (int i = 0; i < phoneCount; i++)
            {
                qDebug() << "Введите телефон #" << (i + 1) << ":";
                QString phone;
                in >> phone;
                phones.append(phone);
            }

            if (phonebook.editContact(index, lastName, firstName, middleName,
                                       address, birthDate, email, phones))
            {
                qDebug() << "Контакт успешно отредактирован!";
            }
            else
            {
                qDebug() << "Ошибка при редактировании!";
            }
            break;
        }
        case 9:
        {
            qDebug() << "\n--- Удаление контакта ---";
            qDebug() << "Введите номер контакта (начиная с 1): ";
            int index;
            in >> index;
            index--;

            if (phonebook.removeContact(index))
            {
                qDebug() << "Контакт успешно удален!";
            }
            else
            {
                qDebug() << "Ошибка при удалении!";
            }
            break;
        }
        case 0:
            qDebug() << "До свидания!";
            break;
        default:
            qDebug() << "Неверный выбор!";
            break;
        }

    } while (choice != 0);

    return 0;
}
