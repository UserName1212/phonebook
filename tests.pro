TEMPLATE = app
CONFIG += console qt testlib
CONFIG -= app_bundle
CONFIG -= main

SOURCES += \
    tests/main.cpp \
    tests/test_validator.cpp \
    tests/test_contact.cpp \
    src/contact.cpp \
    src/validator.cpp

HEADERS += \
    tests/test_validator.h \
    tests/test_contact.h \
    src/contact.h \
    src/validator.h

QT += core testlib

INCLUDEPATH += src

QMAKE_CXXFLAGS += -Wall -Wextra
