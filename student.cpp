#include "student.h"

// Constructor
Student::Student()
{
}

// Getters & Setters
void Student::setNumber(const QString &studentNumber)
{
    this->studentNumber = studentNumber;
}

QString Student::getNumber() const
{
    return studentNumber;
}

// Modules
void Student::addModule(const QString &moduleCode, int mark)
{
    modules[moduleCode] = mark;
}

QMap<QString, int> Student::getModules() const
{
    return modules;
}

// Average
double Student::average() const
{
    if(modules.isEmpty())
        return 0.0;

    int total = 0;

    for(auto mark : modules)
    {
        total += mark;
    }

    return static_cast<double>(total) / modules.size();
}

// Graduation
bool Student::graduate() const
{
    int passedModules = 0;
    int firstYear = 0;
    int thirdYear = 0;

    for(auto it = modules.begin(); it != modules.end(); ++it)
    {
        if(it.value() >= 50)
        {
            passedModules++;

            QString code = it.key();

            if(code.length() >= 4)
            {
                if(code[3] == '1')
                    firstYear++;

                if(code[3] == '3')
                    thirdYear++;
            }
        }
    }

    return (passedModules >= 5 &&
            firstYear <= 2 &&
            thirdYear >= 1);
}