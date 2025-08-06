#include "processmanager.h"
#include <QProcess>
#include <QStringList>

QVector<ProcessInfo> ProcessManager::getProcessList() {
    QVector<ProcessInfo> list;
    QProcess process;
    process.start("tasklist");
    process.waitForFinished();
    QString output = process.readAllStandardOutput();
    QStringList lines = output.split("\n", Qt::SkipEmptyParts);
    for (int i = 3; i < lines.size(); ++i) {
        QString line = lines[i].simplified();
        QStringList parts = line.split(" ");
        if (parts.size() >= 5) {
            ProcessInfo info;
            info.name = parts[0];
            info.pid = parts[1].toInt();
            info.memory = parts.last();
            list.append(info);
        }
    }
    return list;
}

bool ProcessManager::killProcess(int pid) {
    QProcess process;
    process.start("taskkill", QStringList() << "/PID" << QString::number(pid) << "/F");
    process.waitForFinished();
    QString output = process.readAllStandardOutput();
    return output.contains("SUCCESS");
}
