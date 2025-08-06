#include "mainwindow.h"
#include "processmanager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), processTable(new QTableWidget), refreshButton(new QPushButton("Atualizar")), killButton(new QPushButton("Finalizar Processo")) {
    setupUI();
    updateProcessList();
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::updateProcessList);
    connect(killButton, &QPushButton::clicked, this, &MainWindow::killSelectedProcess);
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout;
    QHBoxLayout *buttonLayout = new QHBoxLayout;

    processTable->setColumnCount(3);
    processTable->setHorizontalHeaderLabels({"PID", "Nome", "Memória"});
    processTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    buttonLayout->addWidget(refreshButton);
    buttonLayout->addWidget(killButton);

    mainLayout->addWidget(processTable);
    mainLayout->addLayout(buttonLayout);
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);
    setWindowTitle("Gerenciador de Tarefas");
    resize(600, 400);
}

void MainWindow::updateProcessList() {
    processTable->setRowCount(0);
    auto processes = ProcessManager::getProcessList();
    for (int i = 0; i < processes.size(); ++i) {
        processTable->insertRow(i);
        processTable->setItem(i, 0, new QTableWidgetItem(QString::number(processes[i].pid)));
        processTable->setItem(i, 1, new QTableWidgetItem(processes[i].name));
        processTable->setItem(i, 2, new QTableWidgetItem(processes[i].memory));
    }
}

void MainWindow::killSelectedProcess() {
    bool ok;
    int pid = QInputDialog::getInt(this, "Finalizar Processo", "Digite o PID:", 0, 0, 999999, 1, &ok);
    if (ok) {
        bool success = ProcessManager::killProcess(pid);
        QMessageBox::information(this, "Resultado", success ? "Processo finalizado com sucesso." : "Falha ao finalizar o processo.");
        updateProcessList();
    }
}
