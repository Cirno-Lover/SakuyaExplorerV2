//
// Created by Cirno Lover on 10/7/26.
//

#ifndef SAKUYAEXPLORERV2_MAINWINDOW_H
#define SAKUYAEXPLORERV2_MAINWINDOW_H
#include <QWidget>
#include <QPixmap>
#include <QList>
#include <QFileInfo>
#include <QModelIndexList>
#include <QListWidgetItem>
#include <QByteArray>
#include <QPoint>
#include <QStringList>
#include <QUrl>
#include <QCoreApplication>

#include "FileOperations.h"
#include "OperationHandler.h"
#include "SearchHandler.h"

class QShortcut;
class QKeySequence;
class QLineEdit;
class QLabel;
class QFileSystemModel;
class QListView;
class QModelIndex;
class QPushButton;
class QMessageBox;
class QResizeEvent;
class QVBoxLayout;
class QHBoxLayout;
class QClipboard;
class QListWidget;
class QSettings;
class QThread;
class QComboBox;
class atomic;
class QMenu;
class QAction;
class QDialog;
class QCheckBox;
class QTabWidget;
class SakuyaListView;
class QTabBar;
class QProgressBar;

class MainWindow : public QWidget {
    Q_OBJECT
    QSettings *settings;
    bool initSorting = false;
    bool trashing = false;
    bool deleting = false;
    bool displayingSettings = false;
    bool showHidden;
    bool showAllVolumes;
    bool showBookmarks;
    bool blasphemous;
    bool enableTabs;
    bool hideHeader;
    bool hideName;
    bool hideFileSize;
    bool hideFileType;
    bool hideDateModified;
    int sortStyleIndex;
    int tabToAlter = 0;
    QVBoxLayout *vlayout;
    QVBoxLayout *bookmarkLayout;
    QVBoxLayout *settingsLayout;
    QVBoxLayout *collisionLayout;
    QVBoxLayout *accessVLayout;
    QHBoxLayout *hlayout;
    // The layout for the progress indicator and cancel button during operations.
    QHBoxLayout *opLayout;
    QString upPath;
    QString renamePath;
    QString args;
    QString rightClickedPath;
    QList<QString> deletePaths;
    QModelIndexList deleteList;
    QStringList volumePaths;
    QStringList hidePaths;
    QStringList bookmarkPaths;
    QStringList tabsPaths;
    QLineEdit *pathBar;
    QLineEdit *nameBar;
    QLineEdit *searchBar;
    QPixmap sak{QCoreApplication::applicationDirPath() + "/Media/Sakuya.png"};
    QLabel *sakuya;
    QLabel *helpL;
    QLabel *deleteConfirm;
    QProgressBar *opBar;
    // op = Operation
    QLabel *opProgress;
    QLabel *bookmarkTitle;
    QLabel *sortStyleOptionsHeader;
    QLabel *collisionText;
    QLabel *accessText;
    QFileSystemModel *model;
    SakuyaListView *listView;
    QFileInfo deleteInfo;
    QShortcut *rightP;
    QShortcut *leftP;
    QShortcut *ctrlF;
    QShortcut *esc;
    QShortcut *F1;
    QShortcut *ctrlShiftN;
    QShortcut *ctrlN;
    QShortcut *F2;
    QShortcut *del;
    QShortcut *shiftDel;
    QShortcut *ctrlH;
    QShortcut *ctrlC;
    QShortcut *ctrlV;
    QShortcut *ctrlX;
    QShortcut *ctrlShiftD;
    QShortcut *ctrlA;
    QShortcut *space;
    QShortcut *alt;
    QShortcut *ctrlShiftF;
    QShortcut *altX;
    QShortcut *altEnter;
    QShortcut *F5;
    QShortcut *ctrlB;
    QShortcut *ctrlShiftB;
    QShortcut *ctrlRight;
    QShortcut *ctrlLeft;
    QShortcut *ctrlUp;
    QShortcut *ctrlDown;
    QShortcut *shiftF2;
    QShortcut *altF12;
    QShortcut *F8;
    QShortcut *ctrlT;
    QShortcut *ctrlW;
    QShortcut *ctrlTab;
    QShortcut *ctrlShiftTab;
    QMessageBox *help;
    QMessageBox *openFail;
    QMessageBox *newFolderFail;
    QMessageBox *trashFail;
    QMessageBox *fail;
    QMessageBox *promptPasteRetry;
    // MB = Message Box
    QMessageBox *propertiesMB;
    QMessageBox *bookmarkFail;
    QMessageBox *pasteFail;
    QDialog *settingsMenu;
    QDialog *collisionMenu;
    QDialog *accessDenied;
    QCheckBox *showHiddenCheck;
    QCheckBox *showAllVolumesCheck;
    QCheckBox *showBookmarksCheck;
    QCheckBox *blasphemousCheck;
    QCheckBox *enableTabsCheck;
    QCheckBox *hideHeaderCheck;
    QCheckBox *hideNameCheck;
    QCheckBox *hideFileSizeCheck;
    QCheckBox *hideFileTypeCheck;
    QCheckBox *hideDateModifiedCheck;
    QComboBox *sortOptions;
    QComboBox *collisionOptions;
    QPushButton *promptPasteY;
    QPushButton *promptPasteN;
    QPushButton *cancelOp;
    QPushButton *cancelSearch;
    QPushButton *collisionChoiceSelected;
    QClipboard *clipboard;
    QListWidget *volumeList;
    QListWidget *searchList;
    QListWidget *bookmarkList;
    QListWidgetItem *itemToRename;
    QThread *opHandlerThread;
    QThread *searchThread;
    QMenu *contextMenu;
    QMenu *openWithMenu;
    QAction *properties;
    QAction *rename;
    QAction *open;
    QAction *copy;
    QAction *cut;
    QAction *paste;
    QAction *trash;
    QAction *permanentDelete;
    QAction *newFolder;
    QAction *newFile;
    QAction *removeBookmark;
    QAction *addBookmark;
    QAction *changeBookmarkPath;
    QAction *newTab;
    QAction *renameTab;
    QAction *deleteTab;
    QAction *unzip;
    QTabWidget *tabs;
    QTabBar *tabBar;
    // Op = Operation
    OperationHandler *opHandler;
    SearchHandler *searchHandler;
    FileOperations fileOp;
    void setupLayout();
    void setupFileDisplay();
    void setupSakuya();
    void setupShortcuts();
    void setupModelConnections();
    void setupConnections();
    void setupMessageBoxes();
    void setupClipboard();
    void setupThreads();
    void setupBookmarks();
    void setupContextMenus();
    void setupDialogs();
    void setupTabs();
    void setupFileView(SakuyaListView *view, const QString &path = QString());
    void hideWidgets();
    bool checkRootPath(const QString &path);
    void clearDeleteConfirm();
    QList<QListWidgetItem> createAndSort(QStringList &paths);
    void acceptArgs(const QString &args);
    void createItem(const QString &path, QListWidget *list);
    void changeDirToItem(QListWidgetItem *item);
    void resetView(QListWidget *list);
    void insertNameBar();
    void displayProperties(const QString &path = QString());
    void openItem();
    bool checkUrls(const QList<QUrl> &urls, const QString &path);
    void sendPasteRequests(const QString &path = QString(), const QMimeData *mimeData = nullptr);
    void sendTrashRequests();
    void sendDeleteRequests();
    // Bm = Bookmark
    void addBm();
    void removeBm();
    bool isSameSystem(const QList<QUrl> &Urls, const QString &destPath);
    bool dirContains(const QString &sourcePath, const QString &destPath);
    bool checkToBool(Qt::CheckState state);
    Qt::CheckState boolToCheck(bool state);
    void displayHidden();
    void hideHidden();
    void displayAllVolumes();
    // Hides non-selected volumes.
    void hideVolumes();
    void displayBookmarks();
    void hideBookmarks();
    void handleDroppedFiles(QList<QUrl> urls, QPoint pos);
    void changeTab(int index);
    void removeTab(int index);
    void createTab();
public:
    enum class NewType {File, Folder, Rename, Bookmark, BookmarkPath, TabName};
    enum class CopyType {Copy, Cut};
    NewType type;
    QByteArray createCopyArray(QList<QUrl> urls, CopyType type);
    void pasteDroppedFiles(QList<QUrl> urls, CopyType type, const QString &path = QString());
    void updateSelect();
    void changeDir(const QString &path);
    void changeDDir(const QModelIndex &index);
    void namingF(NewType type);
    void ctrlCX(CopyType type);
    void displayMountedDrives();
    void clearWidgets();
    // Returns the index of a bookmark.
    int indexOfBm(const QString &path);
    void renameBookmark(NewType type, const QString &newName);
    bool isHidden(QString path);
    MainWindow(char *argv[], QWidget *parent = nullptr);
    ~MainWindow();
protected:
    void resizeEvent(QResizeEvent *event) override;
signals:
    void requestPaste(OperationHandler::CopyType type, const QList<QUrl>, const QString &destPath);
    void requestTrash(QList<QString> paths, FileOperations::TrashType type);
    void requestSearch(bool showHidden, const QString &path, const QString &name);
    void requestSize(const QString &path);
};


#endif //SAKUYAEXPLORERV2_MAINWINDOW_H
