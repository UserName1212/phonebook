# Phonebook Project — Задача 2 (Qt GUI + PostgreSQL)

Курсовой проект «Телефонный справочник» на C++11 / Qt5.

## Что реализовано в ветке `task2`

Данная ветка соответствует **Задаче 2**:
- **Графический интерфейс на Qt5 (`MainWindow`):** отображение контактов в таблице `QTableWidget`, форма добавления и редактирования, удаление записей, поиск по нескольким полям (фамилия, имя, отчество, телефон, email, адрес), сортировка по выбранному полю (и по заголовкам таблицы).
- **Два типа хранилища (паттерн «Стратегия» через интерфейс `Storage`):**
  - `FileStorage` — хранение контактов в JSON-файле (`contacts.json`);
  - `DbStorage` — хранение контактов в СУБД **PostgreSQL** (`QPSQL`, таблица `contacts` создаётся автоматически).
- **Выбор хранилища:** определяется при запуске (`./phonebook` — файл, `./phonebook --db` — PostgreSQL) и может переключаться прямо в интерфейсе (**Storage: File / PostgreSQL**).
- **Валидация данных (`Validator`):** регулярные выражения для ФИО (буквы, цифры, дефис, пробел; без дефиса в начале/конце; удаление лишних пробелов), телефонов (`+78121234567`, `88121234567`, `+7(812)1234567`, `8(812)1234567`, `+7(812)123-45-67`, `8(812)123-45-67`), email (удаление пробелов вокруг `@`), даты рождения (проверка диапазона дней с учётом месяцев и високосных лет, дата меньше текущей).
- **Модульные тесты (`tests/`):** `TestValidator` (11 тестов) и `TestContact` (7 тестов).
- **Отчёт:** исходник LaTeX и скомпилированный PDF в папке `report/`.

---

## 1. Клонировать репозиторий

```bash
git clone https://github.com/UserName1212/phonebook.git
cd phonebook
git checkout task2
```

## 2. Зависимости (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install build-essential qtbase5-dev libqt5sql5-psql pkg-config
```

## 3. PostgreSQL

Нужно поднять локальный PostgreSQL или использовать удалённый сервер:

```bash
# Локально:
sudo apt install postgresql
sudo systemctl start postgresql
sudo -u postgres psql -c "CREATE USER phonebook WITH PASSWORD 'phonebook123';"
sudo -u postgres psql -c "CREATE DATABASE phonebook OWNER phonebook;"
```

Параметры подключения по умолчанию в `src/main.cpp`:
- Host: `localhost`
- Port: `5432`
- Database: `phonebook`
- User: `phonebook`
- Password: `phonebook123`

Таблица `contacts` создаётся автоматически при первом запуске с `--db`.

## 4. Сборка

### Основной проект (GUI)

```bash
mkdir build && cd build
qmake ../phonebook.pro
make
cd ..
```

### Тесты

```bash
mkdir build_test && cd build_test
qmake ../tests.pro
make
cd ..
```

## 5. Запуск

### GUI-версия (файловое хранилище по умолчанию)

```bash
cd build
./phonebook
```

### GUI-версия (PostgreSQL)

```bash
cd build
./phonebook --db
```

Также хранилище можно переключать прямо в интерфейсе (выпадающий список **Storage: File / PostgreSQL**).

### Тесты

```bash
cd build_test
export QT_QPA_PLATFORM=offscreen   # на headless-сервере
./tests
```

---

## Ветки и Pull Request'ы

| Ветка | Что внутри |
|-------|-----------|
| `main` | Базовая структура |
| `task1` | Консольное приложение + файловое хранилище + тесты |
| `task2` | Qt GUI + PostgreSQL + переключение хранилища |

Актуальная ветка со всем функционалом — `task2`.
