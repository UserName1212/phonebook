TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle

SOURCES += \
    src/main.cpp \
    src/contact.cpp \
    src/validator.cpp \
    src/filestorage.cpp \
    src/phonebook.cpp \
    src/dbstorage.cpp \
    src/mainwindow.cpp

HEADERS += \
    src/contact.h \
    src/validator.h \
    src/storage.h \
    src/filestorage.h \
    src/phonebook.h \
    src/dbstorage.h \
    src/mainwindow.h

QT += core gui widgets sql

QMAKE_CXXFLAGS += -Wall -Wextra
