#include "mainwindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Central widget
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Process
    process = new QProcess(this);

    // Student list
    studentList = StudentList::getInstance();
    studentList->loadFromXML();

    // Buttons
    addStudentBtn = new QPushButton("Add Student");
    displayBtn = new QPushButton("Display");
    averageBtn = new QPushButton("Average");
    graduateBtn = new QPushButton("Graduate?");

    // Title labels
    searchLbl = new QLabel("Search Student:");

    studentNumTitleLbl = new QLabel("Student Number:");
    moduleCodeTitleLbl = new QLabel("Module Code:");
    markTitleLbl = new QLabel("Mark:");
    averageTitleLbl = new QLabel("Average:");
    graduateTitleLbl = new QLabel("Graduation:");

    // Output labels
    studentNumLbl = new QLabel("-");
    moduleCodeLbl = new QLabel("-");
    markLbl = new QLabel("-");
    averageLbl = new QLabel("-");
    graduateLbl = new QLabel("-");

    // Search edit
    searchEdt = new QLineEdit();
    searchEdt->setPlaceholderText("Enter Student Number");

    // Layouts
    QVBoxLayout *mainLayout = new QVBoxLayout();

    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchLayout->addWidget(searchLbl);
    searchLayout->addWidget(searchEdt);

    QHBoxLayout *studentLayout = new QHBoxLayout();
    studentLayout->addWidget(studentNumTitleLbl);
    studentLayout->addWidget(studentNumLbl);

    QHBoxLayout *moduleLayout = new QHBoxLayout();
    moduleLayout->addWidget(moduleCodeTitleLbl);
    moduleLayout->addWidget(moduleCodeLbl);

    QHBoxLayout *markLayout = new QHBoxLayout();
    markLayout->addWidget(markTitleLbl);
    markLayout->addWidget(markLbl);

    QHBoxLayout *averageLayout = new QHBoxLayout();
    averageLayout->addWidget(averageTitleLbl);
    averageLayout->addWidget(averageLbl);

    QHBoxLayout *graduateLayout = new QHBoxLayout();
    graduateLayout->addWidget(graduateTitleLbl);
    graduateLayout->addWidget(graduateLbl);

    mainLayout->addLayout(searchLayout);

    mainLayout->addSpacing(10);

    mainLayout->addLayout(studentLayout);
    mainLayout->addLayout(moduleLayout);
    mainLayout->addLayout(markLayout);
    mainLayout->addLayout(averageLayout);
    mainLayout->addLayout(graduateLayout);

    mainLayout->addSpacing(15);

    mainLayout->addWidget(addStudentBtn);
    mainLayout->addWidget(displayBtn);
    mainLayout->addWidget(averageBtn);
    mainLayout->addWidget(graduateBtn);

    centralWidget->setLayout(mainLayout);

    // Window
    setWindowTitle("Student Manager");
    resize(420, 300);

    // Connections
    connect(addStudentBtn,
            &QPushButton::clicked,
            this,
            &MainWindow::addStudentClicked);

    connect(displayBtn,
            &QPushButton::clicked,
            this,
            &MainWindow::displayStudent);

    connect(averageBtn,
            &QPushButton::clicked,
            this,
            &MainWindow::displayAverage);

    connect(graduateBtn,
            &QPushButton::clicked,
            this,
            &MainWindow::displayGraduate);

    connect(process,
            &QProcess::readyReadStandardOutput,
            this,
            &MainWindow::readStudentData);
}

MainWindow::~MainWindow()
{
    studentList->saveToXML();
}

void MainWindow::addStudentClicked()
{
    process->start("GetStudent.exe");

    if (!process->waitForStarted())
    {
        QMessageBox::critical(this,
                              "Error",
                              "Unable to start GetStudent.exe");
    }
}

void MainWindow::readStudentData()
{
    QString output = process->readAllStandardOutput().trimmed();

    QStringList data = output.split(",");

    if (data.size() != 3)
    {
        QMessageBox::warning(this,
                             "Error",
                             "Invalid data received.");
        return;
    }

    QString number = data.at(0);
    QString module = data.at(1);
    int mark = data.at(2).toInt();

    int index = studentList->findStudent(number);

    Student *student = nullptr;

    if (index == -1)
    {
        student = new Student();

        student->setNumber(number);

        student->addModule(module, mark);

        studentList->addStudent(student);
    }
    else
    {
        student = studentList->getStudent(index);

        student->addModule(module, mark);
    }

    studentNumLbl->setText(number);
    moduleCodeLbl->setText(module);
    markLbl->setText(QString::number(mark));

    averageLbl->setText("-");
    graduateLbl->setText("-");
}

Student *MainWindow::findCurrentStudent()
{
    QString studentNumber = searchEdt->text().trimmed();

    int index = studentList->findStudent(studentNumber);

    if (index == -1)
    {
        QMessageBox::warning(this,
                             "Student",
                             "Student not found.");

        return nullptr;
    }

    return studentList->getStudent(index);
}

void MainWindow::displayStudent()
{
    Student *student = findCurrentStudent();

    if (student == nullptr)
        return;

    studentNumLbl->setText(student->getNumber());

    if (!student->getModules().isEmpty())
    {
        auto it = student->getModules().constEnd();
        --it;

        moduleCodeLbl->setText(it.key());
        markLbl->setText(QString::number(it.value()));
    }
}

void MainWindow::displayAverage()
{
    Student *student = findCurrentStudent();

    if (student == nullptr)
        return;

    averageLbl->setText(QString::number(student->average(), 'f', 2));
}

void MainWindow::displayGraduate()
{
    Student *student = findCurrentStudent();

    if (student == nullptr)
        return;

    graduateLbl->setText(student->graduate() ? "YES" : "NO");
}