//
// Created by Cirno Lover on 10/21/26.
//

#ifndef SAKUYAEXPLORERV2_FILEOPERATIONS_H
#define SAKUYAEXPLORERV2_FILEOPERATIONS_H
#include <QObject>
#include <QString>
#include <atomic>

class QFileInfo;

class FileOperations : public QObject{
    Q_OBJECT
    bool noFailures = true;
    std::atomic<bool> canceled = false;
    qint64 size = 0;
public:
    void cancel();
    // Reset the value of noFailures to true.
    void resetNF();
    void resetCancel();
    void resetSize();
    enum class TrashType {Trash, Delete, Recursive};
    enum class PasteType {File, Folder, Recursive, SymLink};
    // Across = Across filesystems.
    enum class MoveType {File, Folder, FileAcross, FolderAcross};
    bool newFolder(const QString &path, const QString &name);
    bool newFile(const QString &path, const QString &name);
    bool renameF(const QString &path, const QString &name);
    bool trashFile(const QString &path, TrashType type);
    bool pasteFile(const QString &sourcePath, const QString &destPath, PasteType type, bool replace = false);
    bool moveFile(const QString &sourcePath, const QString &destPath, MoveType type, bool replace = false);
    bool replaceFile(const QString &destPath, const QString &newPath, const QFileInfo &info);
    // Handles situations where a newly created or renamed file has a name that already exists.
    static QString handleFileCollision(const QString &path, const QString &name);
    qint64 directorySize(const QString &path);
    FileOperations(QObject *parent = nullptr);
signals:
    void fileDone();
    void failure(QString error);
};


#endif //SAKUYAEXPLORERV2_FILEOPERATIONS_H
