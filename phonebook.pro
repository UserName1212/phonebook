TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
    src/main.cpp \
    src/contact.cpp \
    src/validator.cpp \
    src/filestorage.cpp \
    src/phonebook.cpp

HEADERS += \
    src/contact.h \
    src/validator.h \
    src/storage.h \
    src/filestorage.h \
    src/phonebook.h

TARGET = phonebook
TARGETCONFIG = file

# Для тестов
TEST_SOURCES = tests/test_validator.cpp tests/test_contact.cpp
TEST_TARGET = phonebook_test

# Для Qt
QT += core core-private
QT -= gui

QMAKE_CXXFLAGS += -Wall -Wextra
