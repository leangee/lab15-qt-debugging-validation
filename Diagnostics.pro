QT += core gui widgets
CONFIG += c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = Diagnostics
SOURCES += main.cpp mainwindow.cpp logger.cpp
HEADERS += mainwindow.h logger.h
