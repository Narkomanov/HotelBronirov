@echo off
echo Генерация UI файлов...

set QTDIR=C:\Qt\6.10.1\msvc2022_64

echo Создаю папку GeneratedFiles...
if not exist "GeneratedFiles" mkdir GeneratedFiles

echo Генерация mainwindow.ui...
"%QTDIR%\bin\uic.exe" mainwindow.ui -o GeneratedFiles\ui_mainwindow.h

echo Генерация loginwindow.ui...
"%QTDIR%\bin\uic.exe" loginwindow.ui -o GeneratedFiles\ui_loginwindow.h

echo Генерация MOC файлов...
"%QTDIR%\bin\moc.exe" mainwindow.h -o GeneratedFiles\moc_mainwindow.cpp
"%QTDIR%\bin\moc.exe" loginwindow.h -o GeneratedFiles\moc_loginwindow.cpp
"%QTDIR%\bin\moc.exe" database.h -o GeneratedFiles\moc_database.cpp

echo Готово!
pause