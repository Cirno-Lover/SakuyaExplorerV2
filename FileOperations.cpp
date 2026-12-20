//
// Created by Cirno Lover on 10/21/26.
//
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFileInfoList>
#include <QProcess>
#include <QUrl>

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
    QString newName = handleFileCollision(path, name);
    if (!dir.mkdir(newName)) {
        emit failure("ERROR: NEW FOLDER OPERATION FAILED. PATH: " + path);
        return false;
    }else {
        return true;
    }
}

bool FileOperations::newFile(const QString &path, const QString &name) {
    QString newName = handleFileCollision(path, name);
    QFile file(path + "/" + newName);
    if (file.open(QIODevice::WriteOnly | QIODevice::NewOnly)) {
        file.close();
        return true;
    }else {
        emit failure("ERROR: NEW FILE OPERATION FAILED. PATH: " + path);
        return false;
    }
}

bool FileOperations::renameF(const QString &path, const QString &name) {
    QFileInfo info(path);
    QDir dir(info.absolutePath());
    if (!dir.rename(info.fileName(), name)) {
        emit failure("ERROR: RENAME OPERATION FAILED. PATH: " + path);
        return false;
    }else {
        return true;
    }
}

bool FileOperations::trashFile(const QString &path, TrashType type) {
    if (type == TrashType::Trash) {
        if (!QFile::moveToTrash(path)) {
            emit failure("ERROR: TRASH OPERATION FAILED. PATH: " + path);
            return false;
        }
        emit fileDone();
    }else if (type == TrashType::Delete) {
        if (!QFile::remove(path)) {
            emit failure("ERROR: DELETE OPERATION FAILED. PATH: " + path);
            return false;
        }
        emit fileDone();
    }else if (type == TrashType::Recursive) {
        QDir dir(path);
        QFileInfo info(path);
        if (info.canonicalFilePath() == "/" || !info.exists() || path.isEmpty() || !info.isDir() && info.isSymLink()) { return false; }
        if (!dir.removeRecursively()) {
            emit failure("ERROR: RECURSIVE DELETE OPERATION FAILED. PATH: " + path);
            return false;
        }
        emit fileDone();
    }
    return true;
}

bool FileOperations::pasteFile(const QString &sourcePath, const QString &destPath, PasteType type, bool replace) {
    if (type == PasteType::File) {
        if (canceled) { return false; }
        QFileInfo info(sourcePath);
        QString name = handleFileCollision(destPath, info.fileName());
        QString newPath = destPath + "/" + name;
        if (!QFile::copy(sourcePath, newPath)) {
            noFailures = false;
            emit failure("ERROR: FILE PASTE OPERATION FAILED. FILE PATH: " + sourcePath);
            return false;
        }else {
            emit fileDone();
        }
        if (replace) {
            if (!replaceFile(destPath, newPath, info)) {
                emit failure("ERROR: COULD NOT REPLACE FILE IN DESTINATION.");
                noFailures = false;
            }
        }
    }else if (type == PasteType::Folder) {
        QFileInfo infoS(sourcePath);
        QString name = handleFileCollision(destPath, infoS.fileName());
        QFileInfo infoD(destPath);
        QDir dir(infoS.canonicalFilePath());
        QDir destDir(infoD.canonicalFilePath());
        QFileInfo info(destDir.absoluteFilePath(name));
        if (info.isSymLink() || info.exists() || dir.relativeFilePath(infoD.canonicalFilePath()) == "." || !dir.relativeFilePath(infoD.canonicalFilePath()).startsWith("../")) { return false; }
        if (!destDir.mkdir(name)) { emit failure("ERROR: TOP LEVEL DIRECTORY COULD NOT BE MADE. PATH: " + sourcePath); return false; }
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
                        emit failure("ERROR: SYMLINK CREATION FAILED. FAILED PATH: " + linkPath);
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
                        emit failure("ERROR: FILE PASTE OPERATION FAILED. FILE PATH: " + list[i].absoluteFilePath());
                    }else {
                        emit fileDone();
                    }
                }else {
                    noFailures = false;
                    emit failure("Unsupported file type: " + list[i].absoluteFilePath());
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
            emit failure("ERROR: SYMLINK CREATION FAILED. FAILED PATH: " + linkPath);
            return false;
        }else {
            emit fileDone();
        }
        if (replace) {
            if (!replaceFile(destPath, newPath, info)) {
                emit failure("ERROR: COULD NOT REPLACE FILE IN DESTINATION.");
                noFailures = false;
            }
        }
    }
    return noFailures;
}

bool FileOperations::moveFile(const QString &sourcePath, const QString &destPath, MoveType type, bool replace) {
    if (type == MoveType::File) {
        QFileInfo info(sourcePath);
        QString name = handleFileCollision(destPath, info.fileName());
        QString newPath = destPath + "/" + name;
        if (QFile::rename(sourcePath, newPath)) {
            if (replace) {
                if (!replaceFile(destPath, newPath, info)) {
                    emit failure("ERROR: COULD NOT REPLACE FILE IN DESTINATION.");
                    return false;
                }
            }
            return true;
        }else {
            emit failure("ERROR: RENAME OPERATION FAILED. PATH: " + sourcePath);
            return false;
        }
    }else if (type == MoveType::Folder) {
        QDir dir;
        QFileInfo info(sourcePath);
        QString name = handleFileCollision(destPath, info.fileName());
        QString newPath = destPath + "/" + name;
        if (dir.rename(sourcePath, newPath)) {
            if (replace) {
                if (!replaceFile(destPath, newPath, info)) {
                    emit failure("ERROR: COULD NOT REPLACE FILE IN DESTINATION.");
                    return false;
                }
            }
            return true;
        }else {
            emit failure("ERROR: RENAME OPERATION FAILED. PATH: " + sourcePath);
            return false;
        }
    }else if (type == MoveType::FileAcross) {
        QFileInfo info(sourcePath);
        if (info.isSymLink()) {
            if (pasteFile(sourcePath, destPath, PasteType::SymLink, replace)) {
                resetNF();
                return QFile::remove(sourcePath);
            }else {
                resetNF();
                emit failure("ERROR: CROSS-FILESYSTEM MOVED FAILED. FAILED PATH: " + sourcePath);
                return false;
            }
        }else if (info.isFile()) {
            if (pasteFile(sourcePath, destPath, PasteType::File, replace)) {
                resetNF();
                return QFile::remove(sourcePath);
            }else {
                resetNF();
                emit failure("ERROR: CROSS-FILESYSTEM MOVED FAILED. FAILED PATH: " + sourcePath);
                return false;
            }
        }
    }else if (type == MoveType::FolderAcross) {
        if (pasteFile(sourcePath, destPath, PasteType::Folder, replace)) {
            resetNF();
            QDir dir(sourcePath);
            return dir.removeRecursively();
        }else {
            resetNF();
            emit failure("ERROR: CROSS-FILESYSTEM MOVED FAILED. FAILED PATH: " + sourcePath);
            return false;
        }
    }
    return false;
}

bool FileOperations::replaceFile(const QString &destPath, const QString &newPath, const QFileInfo &info) {
    QString trashPath;
    if (!QFile::moveToTrash(destPath + "/" + info.fileName(), &trashPath)) {
        emit failure("ERROR: COULD NOT TRASH FILE IN DESTINATION.");
        return false;
    }
    if (!QFile::rename(newPath, destPath + "/" + info.fileName())) {
        emit failure("ERROR: COULD NOT REPLACE FILE IN DESTINATION. RESTORING ORIGINAL FILE...");
        if (!trashPath.isEmpty() && QFile::rename(trashPath, destPath + "/" + info.fileName())) {
            emit failure("FILE RESTORED.");
        }else {
            emit failure("ERROR: COULD NOT RESTORE FILE TO ORIGINAL DESTINATION.");
        }
        return false;
    }
    return true;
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
    if (name.lastIndexOf(".") > 0 && !info.isDir() && !info.isSymLink()) {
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