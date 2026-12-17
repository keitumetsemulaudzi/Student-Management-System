#include "mainwindow.h"
#include "studentinfo.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QIntValidator>
#include <QMessageBox>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Central widget
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Labels
    enterStudNumLbl = new QLabel("Student Number:");
    enterModuleLbl = new QLabel("Module Code:");
    enterMarkLbl = new QLabel("Mark:");

    // Line edits
    studentNumEdt = new QLineEdit();
    moduleCodeEdt = new QLineEdit();
    markEdt = new QLineEdit();

    // Button
    recordBtn = new QPushButton("Record");

    // Placeholders
    studentNumEdt->setPlaceholderText("1234");
    moduleCodeEdt->setPlaceholderText("COS3711");
    markEdt->setPlaceholderText("0 - 100");

    // Validators
    studentNumEdt->setValidator(
        new QRegularExpressionValidator(
            QRegularExpression("^\\d{4}$"), this));

    moduleCodeEdt->setValidator(
        new QRegularExpressionValidator(
            QRegularExpression("^[A-Z]{3}[123]\\d{2}[A-Za-z0-9]$"), this));

    markEdt->setValidator(new QIntValidator(0,100,this));

    // Layout
    QVBoxLayout *layout = new QVBoxLayout();

    layout->addWidget(enterStudNumLbl);
    layout->addWidget(studentNumEdt);

    layout->addWidget(enterModuleLbl);
    layout->addWidget(moduleCodeEdt);

    layout->addWidget(enterMarkLbl);
    layout->addWidget(markEdt);

    layout->addWidget(recordBtn);

    centralWidget->setLayout(layout);

    // Window
    setWindowTitle("GetStudent");
    resize(350,220);

    // Button connection
    connect(recordBtn,&QPushButton::clicked,this,
            &MainWindow::recordButtonClicked);
}

MainWindow::~MainWindow()
{
}

void MainWindow::recordButtonClicked()
{
    // validation
    if(!studentNumEdt->hasAcceptableInput() ||
        !moduleCodeEdt->hasAcceptableInput() ||
        !markEdt->hasAcceptableInput())
    {
        QMessageBox::warning(this,
                             "Invalid Input",
                             "Please enter valid student information.");
        return;
    }

    StudentInfo student;

    student.setStudentNum(studentNumEdt->text());
    student.setModuleCode(moduleCodeEdt->text());
    student.setMark(markEdt->text().toInt());

    QString output =
        student.getStudentNum() + "," +
        student.getModuleCode() + "," +
        QString::number(student.getMark());

    QTextStream out(stdout);
    out << output << Qt::endl;

    qDebug() << output;

}