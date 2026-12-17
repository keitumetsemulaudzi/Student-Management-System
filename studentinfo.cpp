#include "studentinfo.h"

// Constructor
StudentInfo::StudentInfo() : studentNum(""),moduleCode(""),mark(0){
}

// Getters
QString StudentInfo::getStudentNum() const{

    return studentNum;
}

QString StudentInfo::getModuleCode() const{

    return moduleCode;
}

int StudentInfo::getMark() const{

    return mark;
}

// Setters
void StudentInfo::setStudentNum(const QString &studentNum){

    this->studentNum = studentNum;
}

void StudentInfo::setModuleCode(const QString &moduleCode){

    this->moduleCode = moduleCode;
}

void StudentInfo::setMark(int mark){

    this->mark = mark;
}
