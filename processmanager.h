#ifndef PROCESSMANAGER_H
#define PROCESSMANAGER_H

#include <QString>
#include <QVector>

struct ProcessInfo {
    int pid;
    QString name;
    QString memory;
};

class ProcessManager {
public:
    static QVector<ProcessInfo> getProcessList();
    static bool killProcess(int pid);
};

#endif