#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QProcess>
#include <QLineEdit>

#include "studentlist.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // Constructor & Destructor
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:

    // Buttons
    QPushButton *addStudentBtn;
    QPushButton *displayBtn;
    QPushButton *averageBtn;
    QPushButton *graduateBtn;

    // Labels
    QLabel *studentNumTitleLbl;
    QLabel *moduleCodeTitleLbl;
    QLabel *markTitleLbl;
    QLabel *averageTitleLbl;
    QLabel *graduateTitleLbl;
    QLabel *searchLbl;

    // Input
    QLineEdit *searchEdt;

    // Output
    QLabel *studentNumLbl;
    QLabel *moduleCodeLbl;
    QLabel *markLbl;
    QLabel *averageLbl;
    QLabel *graduateLbl;

    // Objects
    QProcess *process;
    StudentList *studentList;

    // Helper
    Student *findCurrentStudent();

private slots:

    // Slots
    void addStudentClicked();
    void readStudentData();
    void displayStudent();
    void displayAverage();
    void displayGraduate();

};

#endif