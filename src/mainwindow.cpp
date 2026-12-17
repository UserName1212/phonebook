#include "mainwindow.h"
#include "filestorage.h"
#include "dbstorage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QApplication>
#include <QTextEdit>
#include <QLabel>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QGroupBox>

MainWindow::MainWindow(Storage *aStorage)
    : storage(aStorage), phonebook(nullptr), editingIndex(-1)
{
    setWindowTitle("Phonebook");
    resize(900, 700);

    phonebook = new Phonebook(storage);

    setupUi();

    storage->load();
    refreshTable();
}

MainWindow::~MainWindow()
{
    delete phonebook;
    delete storage;
}

void MainWindow::setupUi()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Top bar: storage type
    QHBoxLayout *topLayout = new QHBoxLayout();
    QLabel *storageLabel = new QLabel("Storage:");
    storageCombo = new QComboBox();
    storageCombo->addItem("File");
    storageCombo->addItem("PostgreSQL");
    storageCombo->setCurrentIndex(dynamic_cast<DbStorage *>(storage) != nullptr ? 1 : 0);
    connect(storageCombo, QOverload<int>::of(&QComboBox::activated),
            this, &MainWindow::storageTypeChanged);
    topLayout->addWidget(storageLabel);
    topLayout->addWidget(storageCombo);
    topLayout->addStretch();

    // Main table
    table = new QTableWidget();
    table->setColumnCount(7);
    table->setHorizontalHeaderLabels(
        {"Name", "Surname", "Patronymic", "Phone", "Email", "Address", "Birth Date"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(5, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(6, QHeaderView::ResizeToContents);

    // Search
    QGroupBox *searchGroup = new QGroupBox("Search");
    QFormLayout *searchLayout = new QFormLayout();
    searchCombo = new QComboBox();
    searchCombo->addItem("Surname");
    searchCombo->addItem("Name");
    searchCombo->addItem("Patronymic");
    searchCombo->addItem("Phone");
    searchCombo->addItem("Email");
    searchCombo->addItem("Address");
    searchEdit = new QLineEdit();
    searchBtn = new QPushButton("Search");
    connect(searchBtn, &QPushButton::clicked, this, &MainWindow::search);
    searchLayout->addRow("Field:", searchCombo);
    searchLayout->addRow("Value:", searchEdit);
    searchLayout->addRow("", searchBtn);
    searchGroup->setLayout(searchLayout);

    // Input form
    QGroupBox *formGroup = new QGroupBox("Contact Form");
    QFormLayout *formLayout = new QFormLayout();

    lastNameEdit = new QLineEdit();
    firstNameEdit = new QLineEdit();
    middleNameEdit = new QLineEdit();
    addressEdit = new QLineEdit();
    birthDateEdit = new QLineEdit();
    birthDateEdit->setPlaceholderText("DD.MM.YYYY");
    emailEdit = new QLineEdit();
    phoneEdit = new QLineEdit();
    phoneEdit->setPlaceholderText("+78121234567");

    formLayout->addRow("Surname:", lastNameEdit);
    formLayout->addRow("Name:", firstNameEdit);
    formLayout->addRow("Patronymic:", middleNameEdit);
    formLayout->addRow("Address:", addressEdit);
    formLayout->addRow("Birth Date:", birthDateEdit);
    formLayout->addRow("Email:", emailEdit);
    formLayout->addRow("Phone:", phoneEdit);

    addPhoneBtn = new QPushButton("+ Add Phone");
    formLayout->addRow("", addPhoneBtn);

    formGroup->setLayout(formLayout);

    // Buttons
    QHBoxLayout *btnLayout = new QHBoxLayout();
    addBtn = new QPushButton("Add");
    removeBtn = new QPushButton("Remove");
    editBtn = new QPushButton("Edit");
    saveBtn = new QPushButton("Save");
    cancelBtn = new QPushButton("Cancel");

    connect(addBtn, &QPushButton::clicked, this, &MainWindow::addContact);
    connect(removeBtn, &QPushButton::clicked, this, &MainWindow::removeContact);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::editContact);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::addContact);
    connect(cancelBtn, &QPushButton::clicked, this, &MainWindow::clearForm);
    connect(addPhoneBtn, &QPushButton::clicked, this, [this]() {
        QString phone = phoneEdit->text().trimmed();
        if (!phone.isEmpty())
        {
            currentPhones.append(phone);
            phoneEdit->clear();
        }
    });

    btnLayout->addWidget(addBtn);
    btnLayout->addWidget(removeBtn);
    btnLayout->addWidget(editBtn);
    btnLayout->addStretch();

    // Sort
    QHBoxLayout *sortLayout = new QHBoxLayout();
    QLabel *sortLabel = new QLabel("Sort by:");
    sortCombo = new QComboBox();
    sortCombo->addItem("Surname");
    sortCombo->addItem("Name");
    sortCombo->addItem("Patronymic");
    sortCombo->addItem("Phone");
    sortCombo->addItem("Email");
    sortBtn = new QPushButton("Sort");
    connect(sortBtn, &QPushButton::clicked, this, &MainWindow::sortField);
    sortLayout->addWidget(sortLabel);
    sortLayout->addWidget(sortCombo);
    sortLayout->addWidget(sortBtn);

    // Main grid
    QGridLayout *mainLayout = new QGridLayout(centralWidget);
    mainLayout->addLayout(topLayout, 0, 0, 1, 2);
    mainLayout->addWidget(table, 1, 0, 1, 2);
    mainLayout->addWidget(searchGroup, 2, 0, 1, 1);
    mainLayout->addWidget(formGroup, 2, 1, 1, 1);
    mainLayout->addLayout(btnLayout, 3, 0, 1, 1);
    mainLayout->addLayout(sortLayout, 3, 1, 1, 1);
    mainLayout->addWidget(saveBtn, 4, 0);
    mainLayout->addWidget(cancelBtn, 4, 1);
}

void MainWindow::refreshTable()
{
    table->setRowCount(0);
    QList<Contact> contacts = storage->getAllContacts();
    for (int i = 0; i < contacts.size(); i++)
    {
        const Contact &c = contacts[i];
        int row = table->rowCount();
        table->insertRow(row);

        table->setItem(row, 0, new QTableWidgetItem(c.getFirstName()));
        table->setItem(row, 1, new QTableWidgetItem(c.getLastName()));
        table->setItem(row, 2, new QTableWidgetItem(c.getMiddleName()));
        QString phonesStr = c.getPhones().join(", ");
        table->setItem(row, 3, new QTableWidgetItem(phonesStr));
        table->setItem(row, 4, new QTableWidgetItem(c.getEmail()));
        table->setItem(row, 5, new QTableWidgetItem(c.getAddress()));
        table->setItem(row, 6, new QTableWidgetItem(c.getBirthDate()));
    }
}

void MainWindow::addContact()
{
    QString lastName = Validator::trimAndClean(lastNameEdit->text());
    QString firstName = Validator::trimAndClean(firstNameEdit->text());
    QString middleName = Validator::trimAndClean(middleNameEdit->text());
    QString address = Validator::trimAndClean(addressEdit->text());
    QString birthDate = Validator::trimAndClean(birthDateEdit->text());
    QString email = Validator::trimAndClean(emailEdit->text());

    QString pendingPhone = phoneEdit->text().trimmed();
    if (!pendingPhone.isEmpty() && !currentPhones.contains(pendingPhone))
    {
        currentPhones.append(pendingPhone);
        phoneEdit->clear();
    }

    if (!Validator::validateName(lastName))
    {
        QMessageBox::warning(this, "Error", "Invalid surname!");
        return;
    }
    if (!Validator::validateName(firstName))
    {
        QMessageBox::warning(this, "Error", "Invalid name!");
        return;
    }
    if (!middleName.isEmpty() && !Validator::validateName(middleName))
    {
        QMessageBox::warning(this, "Error", "Invalid patronymic!");
        return;
    }
    if (!Validator::validateEmail(email))
    {
        QMessageBox::warning(this, "Error", "Invalid email!");
        return;
    }
    if (currentPhones.isEmpty())
    {
        QMessageBox::warning(this, "Error", "At least one phone required!");
        return;
    }

    for (const QString &p : currentPhones)
    {
        if (!Validator::validatePhone(p))
        {
            QMessageBox::warning(this, "Error", "Invalid phone: " + p);
            return;
        }
    }

    if (!birthDate.isEmpty() && !Validator::validateBirthDate(birthDate))
    {
        QMessageBox::warning(this, "Error", "Invalid birth date!");
        return;
    }

    bool ok = false;
    if (editingIndex >= 0)
    {
        ok = phonebook->editContact(editingIndex, lastName, firstName, middleName,
                                    address, birthDate, email, currentPhones);
        if (!ok)
        {
            QMessageBox::warning(this, "Error", "Failed to update contact!");
            return;
        }
    }
    else
    {
        ok = phonebook->addContact(lastName, firstName, middleName,
                                   address, birthDate, email,
                                   currentPhones[0]);
        if (!ok)
        {
            QMessageBox::warning(this, "Error", "Failed to add contact!");
            return;
        }

        for (int i = 1; i < currentPhones.size(); i++)
        {
            QList<Contact> all = storage->getAllContacts();
            if (!all.isEmpty())
            {
                Contact c = all.last();
                c.addPhone(currentPhones[i]);
                storage->editContact(storage->getCount() - 1, c);
            }
        }
    }

    storage->save();
    clearForm();
    refreshTable();
}

void MainWindow::removeContact()
{
    QList<QTableWidgetItem *> selected = table->selectedItems();
    if (selected.isEmpty())
    {
        QMessageBox::warning(this, "Error", "Select a contact to remove!");
        return;
    }
    int row = selected.first()->row();
    if (storage->removeContact(row))
    {
        storage->save();
        refreshTable();
    }
}

void MainWindow::editContact()
{
    QList<QTableWidgetItem *> selected = table->selectedItems();
    if (selected.isEmpty())
    {
        QMessageBox::warning(this, "Error", "Select a contact to edit!");
        return;
    }
    int row = selected.first()->row();
    QList<Contact> all = storage->getAllContacts();
    if (row < 0 || row >= all.size())
        return;

    Contact c = all[row];
    editingIndex = row;

    lastNameEdit->setText(c.getLastName());
    firstNameEdit->setText(c.getFirstName());
    middleNameEdit->setText(c.getMiddleName());
    addressEdit->setText(c.getAddress());
    birthDateEdit->setText(c.getBirthDate());
    emailEdit->setText(c.getEmail());

    currentPhones = c.getPhones();
    phoneEdit->clear();
    if (!currentPhones.isEmpty())
    {
        phoneEdit->setPlaceholderText(currentPhones.join(", "));
    }
}

void MainWindow::search()
{
    QString value = Validator::trimAndClean(searchEdit->text());
    if (value.isEmpty())
    {
        refreshTable();
        return;
    }

    QList<Contact> results;
    int fieldIndex = searchCombo->currentIndex();

    switch (fieldIndex)
    {
    case 0:
        results = phonebook->searchByField("last_name", value);
        break;
    case 1:
        results = phonebook->searchByField("first_name", value);
        break;
    case 2:
        results = phonebook->searchByField("middle_name", value);
        break;
    case 3:
        results = phonebook->searchByField("phone", value);
        break;
    case 4:
        results = phonebook->searchByField("email", value);
        break;
    case 5:
        results = phonebook->searchByField("address", value);
        break;
    default:
        refreshTable();
        return;
    }

    table->setRowCount(0);
    for (int i = 0; i < results.size(); i++)
    {
        const Contact &c = results[i];
        int row = table->rowCount();
        table->insertRow(row);

        table->setItem(row, 0, new QTableWidgetItem(c.getFirstName()));
        table->setItem(row, 1, new QTableWidgetItem(c.getLastName()));
        table->setItem(row, 2, new QTableWidgetItem(c.getMiddleName()));
        table->setItem(row, 3, new QTableWidgetItem(c.getPhones().join(", ")));
        table->setItem(row, 4, new QTableWidgetItem(c.getEmail()));
        table->setItem(row, 5, new QTableWidgetItem(c.getAddress()));
        table->setItem(row, 6, new QTableWidgetItem(c.getBirthDate()));
    }
}

void MainWindow::sortField()
{
    int fieldIndex = sortCombo->currentIndex();
    QList<Contact> sorted = phonebook->getSortedByField(fieldIndex);

    table->setRowCount(0);
    for (int i = 0; i < sorted.size(); i++)
    {
        const Contact &c = sorted[i];
        int row = table->rowCount();
        table->insertRow(row);

        table->setItem(row, 0, new QTableWidgetItem(c.getFirstName()));
        table->setItem(row, 1, new QTableWidgetItem(c.getLastName()));
        table->setItem(row, 2, new QTableWidgetItem(c.getMiddleName()));
        table->setItem(row, 3, new QTableWidgetItem(c.getPhones().join(", ")));
        table->setItem(row, 4, new QTableWidgetItem(c.getEmail()));
        table->setItem(row, 5, new QTableWidgetItem(c.getAddress()));
        table->setItem(row, 6, new QTableWidgetItem(c.getBirthDate()));
    }
}

void MainWindow::clearForm()
{
    editingIndex = -1;
    lastNameEdit->clear();
    firstNameEdit->clear();
    middleNameEdit->clear();
    addressEdit->clear();
    birthDateEdit->clear();
    emailEdit->clear();
    phoneEdit->clear();
    phoneEdit->setPlaceholderText("+78121234567");
    currentPhones.clear();
}

void MainWindow::storageTypeChanged(int aIndex)
{
    editingIndex = -1;
    delete phonebook;
    delete storage;

    if (aIndex == 0)
    {
        storage = new FileStorage("contacts.json");
    }
    else
    {
        storage = new DbStorage("localhost", 5432, "phonebook",
                               "phonebook", "phonebook123");
    }
    phonebook = new Phonebook(storage);
    storage->load();
    refreshTable();
}
