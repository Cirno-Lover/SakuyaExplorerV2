//
// Created by Cirno Lover on 11/3/26.
//

#ifndef SAKUYAEXPLORERV2_SEARCHHANDLER_H
#define SAKUYAEXPLORERV2_SEARCHHANDLER_H
#include <QString>
#include <QObject>
#include <atomic>

#include "FileOperations.h"

class SearchHandler : public QObject {
    Q_OBJECT
    std::atomic<bool> canceled;
    FileOperations fileOp;
public:
    void resetList();
    SearchHandler(QObject *parent = nullptr);
public slots:
    void searchDir(bool includeHidden, const QString &sourcePath, const QString &name);
    void requestCancel();
    void getDirSize(const QString &path);
signals:
    void resultsFound(const QStringList &results);
    void sizeResult(qint64 size, const QString &path);
};


#endif //SAKUYAEXPLORERV2_SEARCHHANDLER_H
