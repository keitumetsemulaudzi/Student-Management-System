#include "studentlist.h"
#include <QDomDocument>
#include <QDomElement>
#include <QTextStream>
#include <QFile>

// Singleton
StudentList *StudentList::instance = nullptr;

// Constructor
StudentList::StudentList()
{
}

// Instance
StudentList *StudentList::getInstance()
{
    if(instance == nullptr)
    {
        instance = new StudentList();
    }

    return instance;
}

// Functions
void StudentList::addStudent(Student *student)
{
    students.append(student);
}

QList<Student *> StudentList::getList() const
{
    return students;
}

int StudentList::findStudent(const QString &studentNumber) const
{
    for(int i = 0; i < students.size(); i++)
    {
        if(students.at(i)->getNumber() == studentNumber)
        {
            return i;
        }
    }

    return -1;
}

Student *StudentList::getStudent(int index) const
{
    if(index >= 0 && index < students.size())
    {
        return students.at(index);
    }

    return nullptr;
}

int StudentList::size() const
{
    return students.size();
}

// XML
void StudentList::saveToXML()
{
    QDomDocument document;

    QDomElement root = document.createElement("StudentList");
    document.appendChild(root);

    for (Student *student : students)
    {
        QDomElement studentElement = document.createElement("student");
        root.appendChild(studentElement);

        QDomElement numberElement = document.createElement("number");
        numberElement.appendChild(document.createTextNode(student->getNumber()));
        studentElement.appendChild(numberElement);

        QDomElement modulesElement = document.createElement("modules");
        studentElement.appendChild(modulesElement);

        QMap<QString, int> modules = student->getModules();

        for (auto it = modules.begin(); it != modules.end(); ++it)
        {
            QDomElement moduleElement = document.createElement("module");
            modulesElement.appendChild(moduleElement);

            QDomElement codeElement = document.createElement("code");
            codeElement.appendChild(document.createTextNode(it.key()));
            moduleElement.appendChild(codeElement);

            QDomElement markElement = document.createElement("mark");
            markElement.appendChild(document.createTextNode(QString::number(it.value())));
            moduleElement.appendChild(markElement);
        }
    }

    QFile file("students.xml");

    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        return;
    }

    QTextStream stream(&file);
    stream << document.toString(4);

    file.close();
}

void StudentList::loadFromXML()
{
    students.clear();

    QFile file("students.xml");

    if (!file.exists())
        return;

    if (!file.open(QIODevice::ReadOnly))
        return;

    QDomDocument document;

    if (!document.setContent(&file))
    {
        file.close();
        return;
    }

    file.close();

    QDomElement root = document.documentElement();

    QDomNodeList studentNodes = root.elementsByTagName("student");

    for (int i = 0; i < studentNodes.count(); i++)
    {
        QDomElement studentElement = studentNodes.at(i).toElement();

        Student *student = new Student();

        student->setNumber(
            studentElement.firstChildElement("number").text());

        QDomElement modulesElement =
            studentElement.firstChildElement("modules");

        QDomNodeList moduleNodes =
            modulesElement.elementsByTagName("module");

        for (int j = 0; j < moduleNodes.count(); j++)
        {
            QDomElement moduleElement = moduleNodes.at(j).toElement();

            QString code =
                moduleElement.firstChildElement("code").text();

            int mark =
                moduleElement.firstChildElement("mark").text().toInt();

            student->addModule(code, mark);
        }

        students.append(student);
    }
}