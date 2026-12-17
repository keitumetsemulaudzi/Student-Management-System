#ifndef STUDENT_H
#define STUDENT_H

#include <QString>
#include <QMap>

class Student
{
public:
    // Constructor
    Student();

    // Getters & Setters
    void setNumber(const QString &studentNumber);
    QString getNumber() const;

    // Modules
    void addModule(const QString &moduleCode, int mark);
    QMap<QString, int> getModules() const;

    // Functions
    double average() const;
    bool graduate() const;

private:
    // Data
    QString studentNumber;
    QMap<QString, int> modules;
};

#endif