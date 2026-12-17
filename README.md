# Phonebook Project

Курсовой проект «Телефонный справочник» на C++ / Qt5 с поддержкой файлового хранилища (`contacts.json`) и PostgreSQL (`QPSQL`).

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
