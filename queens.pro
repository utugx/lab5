TEMPLATE = app
TARGET = queens

QT -= core gui
CONFIG += console
CONFIG -= app_bundle

SOURCES += \
    main.c \
    queens_matrix.c \
    queens_lecture.c

HEADERS += \
    queens.h