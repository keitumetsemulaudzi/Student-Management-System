#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void recordButtonClicked();

private:

    //ui
    QPushButton *recordBtn;
    QLineEdit *studentNumEdt;
    QLineEdit *moduleCodeEdt;
    QLineEdit *markEdt;
    QLabel *enterStudNumLbl;
    QLabel *enterModuleLbl;
    QLabel *enterMarkLbl;
};

#endif
