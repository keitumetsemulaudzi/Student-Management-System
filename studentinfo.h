#ifndef STUDENTINFO_H
#define STUDENTINFO_H

#include <QString>

class StudentInfo
{
public:
    StudentInfo();

    //Getters
    QString getStudentNum() const;
    QString getModuleCode() const;
    int getMark() const;

    //Setters
    void setStudentNum(const QString &studentNum);
    void setModuleCode(const QString &moduleCode);
    void setMark(int mark);

    //Student Information
private:
    QString studentNum;
    QString moduleCode;
    int mark;
};

#endif
