//
// Created by Cirno Lover on 10/21/26.
//
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFileInfoList>

#include "FileOperations.h"

void FileOperations::cancel() {
    canceled = true;
}

void FileOperations::resetNF() {
    noFailures = true;
}

void FileOperations::resetCancel() {
    canceled = false;
}

void FileOperations::resetSize() {
    size = 0;
}

bool FileOperations::newFolder(const QString &path, const QString &name) {
    QDir dir(path);
    if (!dir.mkdir(name)) {
        return false;
    }else {
        return true;
    }
}

bool FileOperations::newFile(const QString &path, const QString &name) {
    QFile file(path + "/" + name);
    if (file.open(QIODevice::WriteOnly | QIODevice::NewOnly)) {
        file.close();
        return true;
    }else {
        return false;
    }
}

bool FileOperations::renameF(const QString &path, const QString &name) {
    QFileInfo info(path);
    QDir dir(info.absolutePath());
    if (!dir.rename(info.fileName(), name)) {
        return false;
    }else {
        return true;
    }
}

bool FileOperations::trashFile(const QString &path, TrashType type) {
    if (type == TrashType::Trash) {
        if (!QFile::moveToTrash(path)) {
            return false;
        }
        emit fileDone();
    }else if (type == TrashType::Delete) {
        if (!QFile::remove(path)) {
            return false;
        }
        emit fileDone();
    }else if (type == TrashType::Recursive) {
        QDir dir(path);
        QFileInfo info(path);
        if (info.canonicalFilePath() == "/" || !info.exists() || path.isEmpty() || !info.isDir() && info.isSymLink()) { return false; }
        if (!dir.removeRecursively()) {
            return false;
        }
        emit fileDone();
    }
    return true;
}

bool FileOperations::pasteFile(const QString &sourcePath, const QString &destPath, PasteType type) {
    if (type == PasteType::File) {
        if (canceled) { return false; }
        QFileInfo info(sourcePath);
        QString name = handleFileCollision(destPath, info.fileName());
        QString newPath = destPath + "/" + name;
        if (!QFile::copy(sourcePath, newPath)) {
            noFailures = false;
            return false;
        }else {
            emit fileDone();
        }
    }else if (type == PasteType::Folder) {
        QFileInfo infoS(sourcePath);
        QString name = handleFileCollision(destPath, infoS.fileName());
        QFileInfo infoD(destPath);
        QDir dir(infoS.canonicalFilePath());
        QDir destDir(infoD.canonicalFilePath());
        QFileInfo info(destDir.absoluteFilePath(name));
        if (info.isSymLink() || info.exists() || dir.relativeFilePath(infoD.canonicalFilePath()) == "." || !dir.relativeFilePath(infoD.canonicalFilePath()).startsWith("../")) { return false; }
        if (!destDir.mkdir(name)) { return false; }
        QString topDir = destDir.absoluteFilePath(name);
        pasteFile(sourcePath, topDir, PasteType::Recursive);
    }else if (type == PasteType::Recursive) {
        QDir dir(sourcePath);
        QDir destDir(destPath);
        QFileInfoList list = dir.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries | QDir::Hidden | QDir::System);
        for (int i = 0, size = list.size(); i < size; i++) {
            if (!canceled) {
                if (list[i].isSymLink()) {
                    QString linkPath = list[i].readSymLink();
                    QString newPath = destPath + "/" + list[i].fileName();
                    if (!QFile::link(linkPath, newPath)) {
                        noFailures = false;
                    }else {
                        emit fileDone();
                    }
                }else if (list[i].isDir()) {
                    if (!destDir.mkdir(list[i].fileName())) { noFailures = false; return false; }
                    QString newPath = destDir.absoluteFilePath(list[i].fileName());
                    pasteFile(list[i].absoluteFilePath(), newPath, PasteType::Recursive);
                }else if (list[i].isFile()) {
                    QString destFile = destPath + "/" + list[i].fileName();
                    if (!QFile::copy(list[i].absoluteFilePath(), destFile)) {
                        noFailures = false;
                    }else {
                        emit fileDone();
                    }
                }
            }else {
                noFailures = false;
            }
        }
    }else if (type == PasteType::SymLink) {
        if (canceled) { return false; }
        QFileInfo info(sourcePath);
        QString name = handleFileCollision(destPath, info.fileName());
        QString linkPath = info.readSymLink();
        QString newPath = destPath + "/" + name;
        if (!QFile::link(linkPath, newPath)) {
            noFailures = false;
            return false;
        }else {
            emit fileDone();
        }
    }
    return noFailures;
}

bool FileOperations::moveFile(const QString &sourcePath, const QString &destPath, MoveType type) {
    if (type == MoveType::File) {
        QFileInfo info(sourcePath);
        QString name = handleFileCollision(destPath, info.fileName());
        QString newPath = destPath + "/" + name;
        if (QFile::rename(sourcePath, newPath)) {
            return true;
        }
    }else if (type == MoveType::Folder) {
        QDir dir;
        QFileInfo info(sourcePath);
        QString name = handleFileCollision(destPath, info.fileName());
        QString newPath = destPath + "/" + name;
        if (dir.rename(sourcePath, newPath)) {
            return true;
        }
    }else if (type == MoveType::FileAcross) {
        QFileInfo info(sourcePath);
        if (info.isSymLink()) {
            if (pasteFile(sourcePath, destPath, PasteType::SymLink)) {
                resetNF();
                return QFile::remove(sourcePath);
            }else {
                resetNF();
                return false;
            }
        }else if (info.isFile()) {
            if (pasteFile(sourcePath, destPath, PasteType::File)) {
                resetNF();
                return QFile::remove(sourcePath);
            }else {
                resetNF();
                return false;
            }
        }
    }else if (type == MoveType::FolderAcross) {
        if (pasteFile(sourcePath, destPath, PasteType::Folder)) {
            resetNF();
            QDir dir(sourcePath);
            return dir.removeRecursively();
        }else {
            resetNF();
            return false;
        }
    }
    return false;
}

qint64 FileOperations::directorySize(const QString &path) {
    QDir dir(path);
    QFileInfoList list = dir.entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System);
    for (int i = 0; i < list.size(); i++) {
        if (canceled) { return 0; }
        if (list[i].isDir() && !list[i].isSymLink()) {
            if (canceled) { return 0; }
            directorySize(list[i].absoluteFilePath());
        }else if (!list[i].isSymLink()) {
            if (canceled) { return 0; }
            size += list[i].size();
        }
    }
    return size;
}

QString FileOperations::handleFileCollision(const QString &path, const QString &oname) {
    QString name = oname;
    QDir dir(path);
    QFileInfo info(path + "/" + name);
    QString trName;
    QString extension;
    if (name.lastIndexOf(".") > 0 && !info.isDir()) {
        trName = name.left(name.lastIndexOf('.'));
        extension = name.mid(name.lastIndexOf('.'));
    }else {
        trName = name;
        extension = "";
    }
    if (dir.exists(name)) {
        int newIndicator = 2;
        bool exists = true;
        while (exists) {
            if (dir.exists(trName + " (" + QString::number(newIndicator) + ")" + extension)) {
                newIndicator++;
            }else {
                name = trName + (" (" + QString::number(newIndicator) + ")") + extension;
                exists = false;
            }
        }
    }
    return name;
}

FileOperations::FileOperations(QObject *parent) : QObject(parent) {}