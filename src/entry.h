// Entry.h
#pragma once

#include <string>
#include <iostream>

class Directory;  // forward declaration

class Entry {
protected:
    std::string name;
    bool hidden;
    Directory* parent;

public:
    Entry(const std::string& name);
    virtual ~Entry();

    std::string getName() const;
    void rename(const std::string& newName);  // используется для mv
    bool isHidden() const;
    void hide();
    void restore();
    Directory* getParent() const;
    void setParent(Directory* p);

    // Полиморфные методы
    virtual bool isDirectory() const;
    virtual Directory* asDirectory();
    virtual void ls() const;  // вывод содержимого (для директории – дети, для файла – имя)
    virtual void cat() const;                     // показать содержимое
    virtual void edit();                          // редактировать
    virtual void mv(const std::string& newName);  // переименовать
};