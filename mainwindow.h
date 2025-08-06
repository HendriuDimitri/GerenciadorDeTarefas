#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void updateProcessList();
    void killSelectedProcess();

private:
    QTableWidget *processTable;
    QPushButton *refreshButton;
    QPushButton *killButton;
    void setupUI();
};

#endif
