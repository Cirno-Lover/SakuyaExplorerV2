//
// Created by Cirno Lover on 10/27/26.
//

#ifndef SAKUYAEXPLORERV2_OPERATIONHANDLER_H
#define SAKUYAEXPLORERV2_OPERATIONHANDLER_H
#include <QUrl>
#include <QList>
#include <QStringList>

#include "FileOperations.h"

class OperationHandler : public QObject {
    Q_OBJECT
    std::atomic<bool> cancelRequested;
    std::atomic<bool> paused;
    int files = 0;
    int filesDone = 0;
    FileOperations *fileOp;
    void countFiles(const QString &sourcePath = QString());
    void setupConnections();
public:
    enum class CopyType {Copy, Cut};
    enum class HandleType {Ask, Both, Replace, Skip, SkipAll};
private:
    HandleType hType = HandleType::Ask;
public:
    void setHandleType(HandleType type);
    void requestCancel();
    bool checkCancel();
    OperationHandler(QObject *parent = nullptr);
    ~OperationHandler();
public slots:
    void pasteFiles(CopyType type, const QList<QUrl> &urls, const QString &destPath);
    void trashFiles(QList<QString> paths, FileOperations::TrashType type);
    void pause();
signals:
    void filesPasted(CopyType type, bool success, const QStringList &failedPaths = QStringList(), const QString &destPath = QString());
    void progressMade(int filesDone, int filesTotal);
    void trashed(bool success);
    void failure(QString error);
    void collisionFound(QString path);
};


#endif //SAKUYAEXPLORERV2_OPERATIONHANDLER_H
