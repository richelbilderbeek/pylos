# The tests of Pylos. Run with: ./pylos_test

lessThan(QT_MAJOR_VERSION, 6): error("Pylos needs Qt 6")

QT += core gui widgets
CONFIG += c++17

TARGET = pylos_test
TEMPLATE = app

!wasm:!msvc {
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
}

SOURCES += \
    pylos_test.cpp \
    pylosgame.cpp \
    qtpylosboard.cpp \
    qtpyloswindow.cpp

HEADERS += \
    pylosgame.h \
    qtpylosboard.h \
    qtpyloswindow.h

RESOURCES += pylos.qrc

QT += testlib
CONFIG += console
CONFIG -= app_bundle
