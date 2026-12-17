#ifndef STUDENTLIST_H
#define STUDENTLIST_H

#include <QList>
#include "student.h"

class StudentList
{
public:
    // Singleton
    static StudentList *getInstance();

    // Functions
    void addStudent(Student *student);
    QList<Student *> getList() const;
    int findStudent(const QString &studentNumber) const;
    Student *getStudent(int index) const;
    int size() const;

    // XML
    void saveToXML();
    void loadFromXML();

private:
    // Constructor
    StudentList();

    // Data
    static StudentList *instance;
    QList<Student *> students;
};

#endif // STUDENTLIST_H