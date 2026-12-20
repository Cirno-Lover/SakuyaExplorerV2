//
// Created by Cirno Lover on 11/3/26.
//
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>

#include "SearchHandler.h"

void SearchHandler::searchDir(bool includeHidden, const QString &sourcePath, const QString &name) {
    QStringList pathList;
    QDirIterator *it;
    canceled = false;
    if (includeHidden) {
        it = new QDirIterator(sourcePath, QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System, QDirIterator::Subdirectories);
    }else {
        it = new QDirIterator(sourcePath, QDir::AllEntries | QDir::NoDotAndDotDot | QDir::System, QDirIterator::Subdirectories);
    }
    while (it->hasNext() && !canceled) {
        QFileInfo info = it->nextFileInfo();
        QString fName = info.fileName();
        if (fName.contains(name, Qt::CaseInsensitive)) {
            pathList.append(info.absoluteFilePath());
        }
    }
    if (!canceled) {
        emit resultsFound(pathList);
    }
    canceled = false;
    delete it;
}

void SearchHandler::requestCancel() {
    canceled = true;
    fileOp.cancel();
}

void SearchHandler::getDirSize(const QString &path) {
    fileOp.resetCancel();
    fileOp.resetSize();
    qint64 size = fileOp.directorySize(path);
    if (!canceled) {
        emit sizeResult(size, path);
    }
    canceled = false;
    fileOp.resetCancel();
}

SearchHandler::SearchHandler(QObject *parent) : QObject(parent), canceled(false) {}