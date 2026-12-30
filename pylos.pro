# The game Pylos

lessThan(QT_MAJOR_VERSION, 6): error("Pylos needs Qt 6")

QT += core gui widgets
CONFIG += c++17

TARGET = pylos
TEMPLATE = app

!wasm:!msvc {
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
}

SOURCES += \
    main.cpp \
    pylosgame.cpp \
    qtpylosboard.cpp \
    qtpyloswindow.cpp

HEADERS += \
    pylosgame.h \
    qtpylosboard.h \
    qtpyloswindow.h

RESOURCES += pylos.qrc
