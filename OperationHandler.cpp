//
// Created by Cirno Lover on 10/27/26.
//
#include <QStorageInfo>
#include <QDir>
#include <QFileInfo>
#include <sys/stat.h>

#include "OperationHandler.h"


void OperationHandler::countFiles(const QString &sourcePath) {
    QFileInfo info(sourcePath);
    if (!info.isDir()) {
        files++;
    }else {
        QDir dir(sourcePath);
        QFileInfoList list = dir.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries | QDir::Hidden | QDir::System);
        for (int i = 0; i < list.size(); i++) {
            if (cancelRequested) {
                cancelRequested = false;
                return;
            }
            if (list[i].isFile() || list[i].isSymLink()) {
                files++;
            }else if (list[i].isDir() && list[i].exists()) {
                countFiles(list[i].absoluteFilePath());
            }
        }
    }
}

void OperationHandler::setHandleType(HandleType type) {
    hType = type;
}

void OperationHandler::requestCancel() {
    cancelRequested = true;
    fileOp->cancel();
    paused = false;
    paused.notify_one();
}

void OperationHandler::pasteFiles(CopyType type, const QList<QUrl> &urls, const QString &destPath) {
    cancelRequested = false;
    bool success = true;
    QStringList failedPaths;
    files = 0;
    filesDone = 0;
    if (urls.isEmpty()) { return; }
    if (type == CopyType::Copy) {
        for (int i = 0; i < urls.size(); i++) {
            QUrl url = urls[i];
            QString sourcePath = url.toLocalFile();
            countFiles(sourcePath);
        }
        for (int i = 0; i < urls.size(); i++) {
            bool replace = false;
            if (cancelRequested) {
                fileOp->resetCancel();
                cancelRequested = false;
                emit filesPasted(type, true);
                return;
            }
            QUrl url = urls[i];
            if (url.isEmpty() || !url.isLocalFile()) {
                success = false;
            }else {
                QString sourcePath = url.toLocalFile();
                QFileInfo info(sourcePath);
                if (hType == HandleType::Skip) {
                    hType = HandleType::Ask;
                    continue;
                }else if (hType == HandleType::SkipAll) {
                    hType = HandleType::Ask;
                    break;
                }else if (hType == HandleType::Ask) {
                    QFileInfo check(destPath + "/" + info.fileName());
                    if (check.exists() || check.isSymLink()) {
                        paused = true;
                        emit collisionFound(sourcePath);
                        paused.wait(true);
                        i--;
                        continue;
                    }
                }else if (hType == HandleType::Replace) {
                    hType = HandleType::Ask;
                    replace = true;
                }else if (hType == HandleType::Both) {
                    hType = HandleType::Ask;
                }
                if (info.isSymLink()) {
                    if (!fileOp->pasteFile(sourcePath, destPath, FileOperations::PasteType::SymLink, replace)) {
                        fileOp->resetNF();
                        failedPaths.append(sourcePath);
                        success = false;
                    }
                }else if (info.isFile()) {
                    if (!fileOp->pasteFile(sourcePath, destPath, FileOperations::PasteType::File, replace)) {
                        fileOp->resetNF();
                        failedPaths.append(sourcePath);
                        success = false;
                    }
                }else if (info.isDir()) {
                    QString name = FileOperations::handleFileCollision(destPath, info.fileName());
                    QString newPath = destPath + "/" + name;
                    if (!fileOp->pasteFile(sourcePath, destPath, FileOperations::PasteType::Folder, replace)) {
                        fileOp->resetNF();
                        failedPaths.append(sourcePath);
                        success = false;
                    }else if (replace) {
                        if (!fileOp->replaceFile(destPath, newPath, info)) {
                            success = false;
                        }
                    }
                }else {
                    success = false;
                }
            }
        }
    }else if (type == CopyType::Cut) {
        {
            QUrl url = urls[0];
            if (!url.isEmpty() && url.isLocalFile()) {
                QString sourcePath = url.toLocalFile();
                QFileInfo info(sourcePath);
                QStorageInfo sourceSt(info.absolutePath());
                QStorageInfo destSt(destPath);
                if (sourceSt.device() != destSt.device()) {
                    for (int i = 0; i < urls.size(); i++) {
                        QUrl url = urls[i];
                        QString sourcePath = url.toLocalFile();
                        countFiles(sourcePath);
                    }
                }
            }
        }
        for (int i = 0; i < urls.size(); i++) {
            bool replace = false;
            if (cancelRequested) {
                fileOp->resetCancel();
                cancelRequested = false;
                emit filesPasted(type, true);
                return;
            }
            if (hType == HandleType::Skip) {
                hType = HandleType::Ask;
                continue;
            }else if (hType == HandleType::SkipAll) {
                hType = HandleType::Ask;
                break;
            }else if (hType == HandleType::Ask) {
                QString sourcePath = urls[i].toLocalFile();
                QFileInfo info(sourcePath);
                QFileInfo check(destPath + "/" + info.fileName());
                if (check.exists() || check.isSymLink()) {
                    paused = true;
                    emit collisionFound(sourcePath);
                    paused.wait(true);
                    i--;
                    continue;
                }
            }else if (hType == HandleType::Replace) {
                hType = HandleType::Ask;
                replace = true;
            }else if (hType == HandleType::Both) {
                hType = HandleType::Ask;
            }
            QUrl url = urls[i];
            if (url.isEmpty() || !url.isLocalFile()) {
                success = false;
            }else {
                QString sourcePath = url.toLocalFile();
                QFileInfo info(sourcePath);
                QStorageInfo sourceSt(info.absolutePath());
                QStorageInfo destSt(destPath);
                if ((info.isFile() || info.isSymLink()) && sourceSt.device() == destSt.device()) {
                    if (!fileOp->moveFile(sourcePath, destPath, FileOperations::MoveType::File, replace)) {
                        failedPaths.append(sourcePath);
                        success = false;
                    }
                }else if (info.isDir() && sourceSt.device() == destSt.device()) {
                    if (!fileOp->moveFile(sourcePath, destPath, FileOperations::MoveType::Folder, replace)) {
                        failedPaths.append(sourcePath);
                        success = false;
                    }
                }else if ((info.isFile() || info.isSymLink())) {
                    if (!fileOp->moveFile(sourcePath, destPath, FileOperations::MoveType::FileAcross, replace)) {
                        failedPaths.append(sourcePath);
                        success = false;
                    }
                }else if (info.isDir()) {
                    QString name = FileOperations::handleFileCollision(destPath, info.fileName());
                    QString newPath = destPath + "/" + name;
                    if (!fileOp->moveFile(sourcePath, destPath, FileOperations::MoveType::FolderAcross, replace)) {
                        failedPaths.append(sourcePath);
                        success = false;
                    }else if (replace) {
                        if (!fileOp->replaceFile(destPath, newPath, info)) {
                            success = false;
                        }
                    }
                }else {
                    success = false;
                }
            }
        }
    }
    fileOp->resetCancel();
    if (success) {
        emit filesPasted(type, success);
    }else {
        emit filesPasted(type, success, failedPaths, destPath);
    }
}

void OperationHandler::trashFiles(QList<QString> paths, FileOperations::TrashType type) {
    cancelRequested = false;
    files = paths.size();
    filesDone = 0;
    bool noFailures = true;
    if (type == FileOperations::TrashType::Trash) {
        for (int i = 0; i < paths.size(); i++) {
            if (cancelRequested) {
                fileOp->resetCancel();
                cancelRequested = false;
                emit trashed(true);
                return;
            }
            if (!fileOp->trashFile(paths.at(i), FileOperations::TrashType::Trash)) {
                noFailures = false;
            }
        }
    }else if (type == FileOperations::TrashType::Delete) {
        for (int i = 0; i < paths.size(); i++) {
            if (cancelRequested) {
                fileOp->resetCancel();
                cancelRequested = false;
                emit trashed(true);
                return;
            }
            QFileInfo deleteInfo = QFileInfo(paths.at(i));
            if (deleteInfo.isDir() && !paths.at(i).isEmpty() && !deleteInfo.isSymLink()) {
                if (!deleteInfo.isDir() || deleteInfo.isSymLink() || !deleteInfo.exists() && !deleteInfo.isSymLink() || deleteInfo.canonicalFilePath() == "/") {
                    cancelRequested = false;
                    fileOp->resetCancel();
                    emit trashed(false);
                    return;
                }
                if (!fileOp->trashFile(paths.at(i), FileOperations::TrashType::Recursive)) {
                    noFailures = false;
                }
            }else if ((deleteInfo.isSymLink() || deleteInfo.isFile()) && !paths.at(i).isEmpty()) {
                if ((!deleteInfo.isFile() && !deleteInfo.isSymLink()) || (!deleteInfo.exists() && !deleteInfo.isSymLink()) || deleteInfo.canonicalFilePath() == "/") {
                    cancelRequested = false;
                    fileOp->resetCancel();
                    emit trashed(false);
                    return;
                }
                if (!fileOp->trashFile(paths.at(i), FileOperations::TrashType::Delete)) {
                    noFailures = false;
                }
            }
        }
    }
    fileOp->resetCancel();
    emit trashed(noFailures);
}

void OperationHandler::pause() {
    if (paused) {
        paused = false;
        paused.notify_one();
    }else {
        paused = true;
    }
}

void OperationHandler::setupConnections() {
    QObject::connect(fileOp, &FileOperations::fileDone, this, [this]() {
        filesDone++;
        emit progressMade(filesDone, files);
    });
    QObject::connect(fileOp, &FileOperations::failure, this, [this](QString error) {
        emit failure(error);
    });
}

OperationHandler::OperationHandler(QObject *parent) :
QObject(parent),
fileOp(new FileOperations()) {
    setupConnections();
    cancelRequested = false;
    paused = false;
}

OperationHandler::~OperationHandler() {
    delete fileOp;
}