TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle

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

QT += core
QT -= gui

QMAKE_CXXFLAGS += -Wall -Wextra

# Тесты
test.target = phonebook_test
test.CONFIG += console
test.CONFIG -= app_bundle
test.CONFIG -= qt
test.SOURCES += tests/test_validator.cpp tests/test_contact.cpp
test.SOURCES -= src/main.cpp
test.INCLUDEPATH += src
test.DEPENDPATH += src
test.LIBS += -lQt5Core

CONFIG += test
all: test
