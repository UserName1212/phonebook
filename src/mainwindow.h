#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include "contact.h"
#include "phonebook.h"
#include "storage.h"

class QTableWidget;
class QLineEdit;
class QPushButton;
class QComboBox;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(Storage *aStorage);
    ~MainWindow();

private slots:
    void addContact();
    void removeContact();
    void editContact();
    void search();
    void sortField();
    void storageTypeChanged(int aIndex);

private:
    void setupUi();
    void refreshTable();
    void clearForm();
    void fillForm(const Contact &aContact);

    Storage *storage;
    Phonebook *phonebook;
    int editingIndex;

    // Main table
    QTableWidget *table;

    // Search
    QLineEdit *searchEdit;
    QComboBox *searchCombo;
    QPushButton *searchBtn;

    // Form fields
    QLineEdit *lastNameEdit;
    QLineEdit *firstNameEdit;
    QLineEdit *middleNameEdit;
    QLineEdit *addressEdit;
    QLineEdit *birthDateEdit;
    QLineEdit *emailEdit;
    QLineEdit *phoneEdit;
    QPushButton *addPhoneBtn;
    QList<QString> currentPhones;

    // Buttons
    QPushButton *addBtn;
    QPushButton *removeBtn;
    QPushButton *editBtn;
    QPushButton *saveBtn;
    QPushButton *cancelBtn;

    // Sort
    QComboBox *sortCombo;
    QPushButton *sortBtn;

    // Storage type
    QComboBox *storageCombo;
};

#endif // MAINWINDOW_H
