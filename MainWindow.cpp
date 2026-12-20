//
// Created by Cirno Lover on 10/7/26.
//
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QFileSystemModel>
#include <QModelIndex>
#include <QListView>
#include <QDir>
#include <QShortcut>
#include <QKeySequence>
#include <QResizeEvent>
#include <QSizePolicy>
#include <QDebug>
#include <QGuiApplication>
#include <QClipboard>
#include <QMimeData>
#include <QAbstractItemView>
#include <QPushButton>
#include <QStorageInfo>
#include <QListWidget>
#include <QItemSelectionModel>
#include <QSettings>
#include <QVariant>
#include <QThread>
#include <QMessageBox>
#include <algorithm>
#include <QTimer>
#include <QMenu>
#include <QAction>
#include <QCursor>
#include <QDialog>
#include <QCheckBox>
#include <QComboBox>
#include <QTabWidget>
#include <QHeaderView>
#include <QMimeDatabase>
#include <QMimeType>
#include <QProcess>
#include <QTabBar>
#include <QDateTime>
#include <QEventLoop>
#include <QProgressBar>
#include <iostream>
#pragma push_macro("signals")
#undef signals

#include <gio/gio.h>

#pragma pop_macro("signals")

#include "MainWindow.h"
#include "SakuyaListView.h"

void MainWindow::setupLayout() {
    vlayout = new QVBoxLayout(this);
    bookmarkLayout = new QVBoxLayout();
    settingsLayout = new QVBoxLayout(settingsMenu);
    collisionLayout = new QVBoxLayout(collisionMenu);
    accessVLayout = new QVBoxLayout();
    hlayout = new QHBoxLayout();
    opLayout = new QHBoxLayout();

    vlayout->addWidget(pathBar);
    vlayout->addLayout(hlayout);
    vlayout->addLayout(opLayout);

    bookmarkLayout->addWidget(bookmarkTitle);
    bookmarkLayout->addWidget(bookmarkList);

    hlayout->addLayout(bookmarkLayout, 1);
    if (enableTabs) {
        hlayout->addWidget(tabs, 2);
    }else {
        hlayout->addWidget(listView, 2);
    }
    hlayout->addWidget(volumeList, 2);
    hlayout->addWidget(searchList, 2);
    hlayout->addWidget(sakuya);

    opLayout->addWidget(opProgress, 1);
    opLayout->addWidget(opBar, 2);
    opLayout->addWidget(cancelOp, 2);
    opLayout->addWidget(cancelSearch, 2);
    opProgress->hide(); opBar->hide(); cancelOp->hide(); cancelSearch->hide();
    cancelSearch->setMaximumWidth(cancelSearch->width() / 2);
    cancelOp->setMaximumWidth(cancelOp->width() / 2);

    settingsLayout->addWidget(showHiddenCheck);
    settingsLayout->addWidget(showAllVolumesCheck);
    settingsLayout->addWidget(showBookmarksCheck);
    settingsLayout->addWidget(blasphemousCheck);
    settingsLayout->addWidget(sortStyleOptionsHeader);
    settingsLayout->addWidget(sortOptions);
    settingsLayout->addWidget(enableTabsCheck);
    settingsLayout->addWidget(hideHeaderCheck);
    settingsLayout->addWidget(hideNameCheck);
    settingsLayout->addWidget(hideFileSizeCheck);
    settingsLayout->addWidget(hideFileTypeCheck);
    settingsLayout->addWidget(hideDateModifiedCheck);

    collisionLayout->addWidget(collisionText);
    collisionLayout->addWidget(collisionOptions);
    collisionLayout->addWidget(collisionChoiceSelected);

    accessVLayout->addWidget(accessText);

    volumeList->hide();
    searchList->hide();

    hlayout->setContentsMargins(4, 4, 4 ,4);
    hlayout->setSpacing(0);

    helpL->move(width() -helpL->width(), height() - helpL->height());
}

void MainWindow::setupFileDisplay() {
    model = new QFileSystemModel(this);
    model->setRootPath(QDir::homePath());
    if (showHidden) {
        model->setFilter(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System);
    }
    if (sortStyleIndex == 1) {
        model->sort(0, Qt::DescendingOrder);
    }else if (sortStyleIndex == 2) {
        model->sort(1, Qt::AscendingOrder);
    }else if (sortStyleIndex == 3) {
        model->sort(1, Qt::DescendingOrder);
    }else if (sortStyleIndex == 4) {
        model->sort(3, Qt::AscendingOrder);
    }else if (sortStyleIndex == 5) {
        model->sort(3, Qt::DescendingOrder);
    }else if (sortStyleIndex == 6) {
        model->sort(2, Qt::AscendingOrder);
    }else if (sortStyleIndex == 7) {
        model->sort(2, Qt::DescendingOrder);
    }
    listView = new SakuyaListView(this);
    setupFileView(listView);
    if (enableTabs) {
        listView->hide();
    }
}

void MainWindow::setupSakuya() {
    sakuya->setPixmap(sak.scaled(300, 500, Qt::KeepAspectRatio,Qt::SmoothTransformation));
    sakuya->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Ignored);
}

void MainWindow::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    QSize newSize = event->size();
    // 90 is the sweet spot found after visual testing.
    sakuya->setPixmap(sak.scaled(newSize.width(), newSize.height()-90, Qt::KeepAspectRatio,Qt::SmoothTransformation));
    helpL->move(width() - helpL->width() - 2, height() - helpL->height() - 2);
}

void MainWindow::setupShortcuts() {
    rightP = new QShortcut(QKeySequence("right"), this);
    leftP = new QShortcut(QKeySequence("left"), this);
    ctrlF = new QShortcut(QKeySequence("ctrl + F"), this);
    esc = new QShortcut(QKeySequence("esc"), this);
    F1 = new QShortcut(QKeySequence("F1"), this);
    ctrlShiftN = new QShortcut(QKeySequence("ctrl + Shift + N"), this);
    ctrlN = new QShortcut(QKeySequence("ctrl + N"), this);
    F2 = new QShortcut(QKeySequence("F2"), this);
    del = new QShortcut(QKeySequence("del"), this);
    shiftDel = new QShortcut(QKeySequence("shift + del"), this);
    ctrlH = new QShortcut(QKeySequence("ctrl + H"), this);
    ctrlC = new QShortcut(QKeySequence("ctrl + C"), this);
    ctrlV = new QShortcut(QKeySequence("ctrl + V"), this);
    ctrlX = new QShortcut(QKeySequence("ctrl + X"), this);
    ctrlShiftD = new QShortcut(QKeySequence("ctrl + Shift + D"), this);
    ctrlA = new QShortcut(QKeySequence("ctrl + A"), this);
    space = new QShortcut(QKeySequence("space"), this);
    alt = new QShortcut(QKeySequence("alt + Q"), this);
    ctrlShiftF = new QShortcut(QKeySequence("ctrl + Shift + F"), this);
    altX = new QShortcut(QKeySequence("alt + X"), this);
    altEnter = new QShortcut(QKeySequence("alt + return"), this);
    F5 = new QShortcut(QKeySequence("F5"), this);
    ctrlB = new QShortcut(QKeySequence("ctrl + B"), this);
    ctrlShiftB = new QShortcut(QKeySequence("ctrl + shift + B"), this);
    ctrlRight = new QShortcut(QKeySequence("ctrl + right"), this);
    ctrlLeft = new QShortcut(QKeySequence("ctrl + left"), this);
    ctrlUp = new QShortcut(QKeySequence("ctrl + up"), this);
    ctrlDown = new QShortcut(QKeySequence("ctrl + down"), this);
    shiftF2 = new QShortcut(QKeySequence("shift + F2"), this);
    altF12 = new QShortcut(QKeySequence("alt + F12"), this);
    F8 = new QShortcut(QKeySequence("F8"), this);
    ctrlT = new QShortcut(QKeySequence("ctrl + T"), this);
    ctrlW = new QShortcut(QKeySequence("ctrl + W"), this);
    ctrlTab = new QShortcut(QKeySequence("ctrl + Tab"), this);
    ctrlShiftTab = new QShortcut(QKeySequence("ctrl + shift + tab"), this);
    rightP->setContext(Qt::WindowShortcut);
    leftP->setContext(Qt::WindowShortcut);
    ctrlF->setContext(Qt::WindowShortcut);
    esc->setContext(Qt::WindowShortcut);
    F1->setContext(Qt::WindowShortcut);
    ctrlShiftN->setContext(Qt::WindowShortcut);
    ctrlN->setContext(Qt::WindowShortcut);
    F2->setContext(Qt::WindowShortcut);
    del->setContext(Qt::WindowShortcut);
    shiftDel->setContext(Qt::WindowShortcut);
    ctrlH->setContext(Qt::WindowShortcut);
    ctrlC->setContext(Qt::WindowShortcut);
    ctrlV->setContext(Qt::WindowShortcut);
    ctrlX->setContext(Qt::WindowShortcut);
    ctrlShiftD->setContext(Qt::WindowShortcut);
    ctrlA->setContext(Qt::WindowShortcut);
    space->setContext(Qt::WindowShortcut);
    alt->setContext(Qt::WindowShortcut);
    ctrlShiftF->setContext(Qt::WindowShortcut);
    altX->setContext(Qt::WindowShortcut);
    altEnter->setContext(Qt::WindowShortcut);
    F5->setContext(Qt::WindowShortcut);
    ctrlB->setContext(Qt::WindowShortcut);
    ctrlShiftB->setContext(Qt::WindowShortcut);
    ctrlRight->setContext(Qt::WindowShortcut);
    ctrlLeft->setContext(Qt::WindowShortcut);
    ctrlUp->setContext(Qt::WindowShortcut);
    ctrlDown->setContext(Qt::WindowShortcut);
    shiftF2->setContext(Qt::WindowShortcut);
    altF12->setContext(Qt::WindowShortcut);
    F8->setContext(Qt::ApplicationShortcut);
    ctrlT->setContext(Qt::WindowShortcut);
    ctrlW->setContext(Qt::WindowShortcut);
    ctrlTab->setContext(Qt::WindowShortcut);
    ctrlShiftTab->setContext(Qt::WindowShortcut);
}

void MainWindow::setupMessageBoxes() {
    help->setText("Double Click or press Right Arrow to enter a directory or open a file."
                  "\nLeft arrow to go up a directory."
                  "\nRight click to access the context menu."
                  "\nEnter a directory into the path bar at the top to go directly to it."
                  "\nCTRL+F to focus the path bar."
                  "\nCTRL+SHIFT+N to create a new folder/directory."
                  "\nPress DELETE twice to move the selected files or directories to Trash."
                  "\nPress SHIFT+DELETE twice to permanently the selected files or directories."
                  "\nCTRL+H to toggle show hidden files/directories and bookmarks to hidden files/directories."
                  "\nCTRL+C to copy the selected files or directories."
                  "\nCTRL+X to cut the selected files or directories."
                  "\nCTRL+V to paste or move files or directories."
                  "\nGUIDE: CTRL+C -> CTRL+V to copy files/directories. CTRL+X -> CTRL+V to move them."
                  "\nCTRL+SHIFT+D to show mounted volumes."
                  "\nWhile mounted volumes are shown, CTRL+A to toggle show all volumes."
                  "\nWhile all volumes are shown, press spacebar to add a volume to the default list."
                  "\nWhile only the default and selected volumes are shown, press spacebar to remove it from the list."
                  "\nCTRL+SHIFT+F to search the current directory."
                  "\nALT+X to reset most widgets back to the default state, and cancel ongoing operations. (e.g. copying, searching, etc.)"
                  "\nF5 to refresh the file system model."
                  "\nCTRL+B to bookmark the selected directory or file. Bookmarked paths appear on the left. Press on bookmarked path to remove it."
                  "\nCTRL+SHIFT+B to hide the bookmark widget."
                  "\nCTRL+UP/DOWN to move a bookmark up or down in the order."
                  "\nSHIFT+F2 to change the path for a bookmark."
                  "\nF8 to open the settings menu."
                  "\nF1 to show this menu.");
    help->setWindowTitle("Help");
    openFail->setText("Failed to open the selected file.\nThe system could not handle the opening request.");
    openFail->setWindowTitle("Error");
    newFolderFail->setText("Failed to create/rename directory or file.");
    newFolderFail->setWindowTitle("Error");
    trashFail->setText("Failed to trash or delete the selected file.");
    trashFail->setWindowTitle("Error");
    fail->setText("The operation could not be performed, or may have been only partially completed.");
    fail->setWindowTitle("Error");
    promptPasteRetry->setWindowTitle("Error");
    promptPasteRetry->setText("One or more files or folders failed to paste/move in the previous operation. Try again?");
    promptPasteY = promptPasteRetry->addButton("Yes", QMessageBox::YesRole);
    promptPasteN = promptPasteRetry->addButton("No", QMessageBox::NoRole);
    propertiesMB->setWindowTitle("Properties");
    bookmarkFail->setWindowTitle("Error");
    pasteFail->setWindowTitle("Error");
}

void MainWindow::setupClipboard() {
    clipboard = QGuiApplication::clipboard();
}

void MainWindow::setupThreads() {
    opHandler->moveToThread(opHandlerThread);
    searchHandler->moveToThread(searchThread);
    opHandlerThread->start();
    searchThread->start();
}

void MainWindow::setupBookmarks() {
    QStringList failures = QStringList();
    bookmarkList->clear();
    int size = settings->beginReadArray("bookmarks/bookmarkData");
    for (int i = 0; i < size; i++) {
        QListWidgetItem *item = new QListWidgetItem();
        settings->setArrayIndex(i);
        QString name = settings->value("name").toString();
        QString path = settings->value("path").toString();
        QFileInfo info(path);
        if (!info.exists()) {
            failures.append(path);
        }
        item->setText(name);
        item->setData(Qt::UserRole, path);
        if (!isHidden(path) || showHidden) {
            bookmarkList->addItem(item);
        }
    }
    settings->endArray();
    if (!failures.isEmpty()) {
        QString fails;
        for (int i = 0; i < failures.size(); i++) {
            fails.append(failures[i] + "\n");
        }
        bookmarkFail->setText("One or more bookmarks failed to load properly.\nFailed Paths:" + fails);
        QTimer::singleShot(0, this, [this]() {
            bookmarkFail->show();
        });
    }
}

void MainWindow::setupContextMenus() {
    setContextMenuPolicy(Qt::CustomContextMenu);
    contextMenu = new QMenu(this);
    openWithMenu = new QMenu(this);
    openWithMenu->setTitle("Open With...");
    properties->setText("Properties");
    rename->setText("Rename");
    open->setText("Open");
    copy->setText("Copy");
    cut->setText("Cut");
    paste->setText("Paste");
    trash->setText("Move to trash");
    permanentDelete->setText("Delete");
    newFolder->setText("New Folder...");
    newFile->setText("New File...");
    removeBookmark->setText("Remove Bookmark");
    addBookmark->setText("Bookmark");
    changeBookmarkPath->setText("Change Bookmark Path...");
    newTab->setText("New Tab");
    renameTab->setText("Rename Tab");
    deleteTab->setText("Delete Tab");
    unzip->setText("Unzip");
}

void MainWindow::setupDialogs() {
    settingsMenu->setWindowTitle("Settings");
    settingsMenu->setLayout(settingsLayout);
    collisionMenu->setWindowTitle("Error");
    collisionMenu->setLayout(collisionLayout);
    accessDenied->setWindowTitle("Error");
    accessDenied->setLayout(accessVLayout);
    showHiddenCheck->setCheckable(true);
    showHiddenCheck->setText("Show hidden files/directories");
    showHiddenCheck->setCheckState(boolToCheck(showHidden));
    showAllVolumesCheck->setCheckable(true);
    showAllVolumesCheck->setText("Show all volumes when viewing filesystems");
    showAllVolumesCheck->setCheckState(boolToCheck(showAllVolumes));
    showBookmarksCheck->setCheckable(true);
    showBookmarksCheck->setText("Show bookmarks");
    showBookmarksCheck->setCheckState(boolToCheck(showBookmarks));
    blasphemousCheck->setCheckable(true);
    blasphemousCheck->setText("Enable Blasphemous Mode (Hide Sakuya image)");
    blasphemousCheck->setCheckState(boolToCheck(blasphemous));
    enableTabsCheck->setCheckable(true);
    enableTabsCheck->setText("Enable Tabs (Restart to take effect)");
    enableTabsCheck->setCheckState(boolToCheck(enableTabs));
    hideHeaderCheck->setCheckable(true);
    hideHeaderCheck->setText("Hide file view header");
    hideHeaderCheck->setCheckState(boolToCheck(hideHeader));
    hideNameCheck->setCheckable(true);
    hideNameCheck->setText("Hide file names");
    hideNameCheck->setCheckState(boolToCheck(hideName));
    hideFileSizeCheck->setCheckable(true);
    hideFileSizeCheck->setText("Hide file sizes");
    hideFileSizeCheck->setCheckState(boolToCheck(hideFileSize));
    hideFileTypeCheck->setCheckable(true);
    hideFileTypeCheck->setText("Hide file types");
    hideFileTypeCheck->setCheckState(boolToCheck(hideFileType));
    hideDateModifiedCheck->setCheckable(true);
    hideDateModifiedCheck->setText("Hide date last modified");
    hideDateModifiedCheck->setCheckState(boolToCheck(hideDateModified));
    sortOptions->addItem("A-Z");
    sortOptions->addItem("Z-A");
    sortOptions->addItem("File Size (Ascending)");
    sortOptions->addItem("File Size (Descending)");
    sortOptions->addItem("Date last modified (Ascending)");
    sortOptions->addItem("Date last modified (Descending)");
    sortOptions->addItem("File Type (A-Z)");
    sortOptions->addItem("File Type (Z-A)");
    sortOptions->setPlaceholderText("File sort style...");
    sortOptions->setCurrentIndex(sortStyleIndex);
    collisionOptions->addItem("Keep both items");
    collisionOptions->addItem("Replace file in destination");
    collisionOptions->addItem("Skip this item");
    collisionOptions->addItem("Cancel operation");
}

void MainWindow::setupTabs() {
    if (tabsPaths.size() == 1 && tabsPaths[0] == "") { return; }
    for (int i = 0; i < tabsPaths.size(); i++) {
        SakuyaListView *listViewTab = new SakuyaListView(this);
        setupFileView(listViewTab, tabsPaths[i]);
        QObject::connect(listViewTab, &QListView::doubleClicked, this, [this](QModelIndex index) {
            changeDir(model->filePath(index));
        });
        QObject::connect(listViewTab, &SakuyaListView::filesDropped, this, [this](QList<QUrl> urls, QPoint pos) {
            handleDroppedFiles(urls, pos);
        });
        QFileInfo info(tabsPaths[i]);
        tabs->addTab(listViewTab, info.fileName());
    }
    tabBar = tabs->tabBar();
    tabBar->setContextMenuPolicy(Qt::CustomContextMenu);
    listView->setFocus();
    updateSelect();
}

void MainWindow::setupFileView(SakuyaListView *view, const QString &path) {
    view->setModel(model);
    QFileInfo info(path);
    if (path.isEmpty() || !info.exists()|| !info.isDir()) {
        view->setRootIndex(model->index(QDir::homePath()));
    }else {
        view->setRootIndex(model->index(path));
    }
    view->setRootIsDecorated(false);
    view->setItemsExpandable(false);
    view->setIndentation(0);
    view->setSelectionMode(QAbstractItemView::ExtendedSelection);
    view->setSelectionBehavior(QAbstractItemView::SelectRows);
    view->setHeaderHidden(hideHeader);
    view->setAllColumnsShowFocus(true);
    view->setColumnHidden(0, hideName);
    view->setColumnHidden(1, hideFileSize);
    view->setColumnHidden(2, hideFileType);
    view->setColumnHidden(3, hideDateModified);
}

void MainWindow::hideWidgets() {
    nameBar->hide();
    searchBar->hide();
    deleteConfirm->hide();
    opProgress->hide();
    cancelOp->hide();
    cancelSearch->hide();
}

bool MainWindow::checkRootPath(const QString &path) {
    if ((!path.startsWith("/home/") && !(path == "/home"))
        && (!path.startsWith("/boot/") && !(path == "/boot"))
        && (!path.startsWith("/tmp/") && !(path == "/tmp"))
        && ((!path.startsWith("/run/") && !(path == "/run")) || path.startsWith("/run/media/"))) {
                return true;
        }else {
            return false;
        }
}

void MainWindow::clearDeleteConfirm() {
    trashing = false;
    deleting = false;
    deleteConfirm->hide();
    deleteConfirm->setStyleSheet("color: #4DA6FF");
    deletePaths.clear();
    deleteList.clear();
}

QList<QListWidgetItem> MainWindow::createAndSort(QStringList &paths) {
    QList<QListWidgetItem> list;
    for (int i = 0; i < paths.size(); i++) {
        QFileInfo info = QFileInfo(paths[i]);
        QListWidgetItem item = QListWidgetItem();
        item.setText(info.fileName());
        item.setData(Qt::UserRole, info.absoluteFilePath());
        list.append(item);
    }
    std::sort(list.begin(), list.end(), [](const QListWidgetItem &a, const QListWidgetItem &b) {
        return QString::compare(a.text(), b.text(), Qt::CaseInsensitive) < 0;
    });
    return list;
}

void MainWindow::acceptArgs(const QString &args) {
    if (args.isEmpty()) { return; }
    changeDir(args);
}

void MainWindow::createItem(const QString &path, QListWidget *list) {
    QFileInfo info(path);
    QListWidgetItem *item = new QListWidgetItem();
    item->setText(info.fileName());
    item->setData(Qt::UserRole, info.absoluteFilePath());
    list->addItem(item);
}

void MainWindow::changeDirToItem(QListWidgetItem *item) {
    if (item == nullptr) { fail->show(); return; }
    QString path = item->data(Qt::UserRole).toString();
    changeDir(path);
}

void MainWindow::resetView(QListWidget *list) {
    list->clear();
    list->hide();
    listView->show();
    listView->setFocus();
}

void MainWindow::insertNameBar() {
    vlayout->insertWidget(1, nameBar);
    nameBar->show();
    nameBar->setFocus();
    nameBar->selectAll();
}

void MainWindow::displayProperties(const QString &path) {
    QFileInfo info = QFileInfo();
        if (listView->hasFocus()) {
            info = QFileInfo(model->filePath(listView->currentIndex()));
        }else if (bookmarkList->hasFocus()) {
            if (bookmarkList->currentItem() == nullptr) { return; }
            info = QFileInfo(bookmarkList->currentItem()->data(Qt::UserRole).toString());
        }else if (searchList->hasFocus()) {
            if (searchList->currentItem() == nullptr) { return; }
            info = QFileInfo(searchList->currentItem()->data(Qt::UserRole).toString());
        }else if (volumeList->hasFocus()) {
            if (volumeList->currentItem() == nullptr) { return; }
            info = QFileInfo(volumeList->currentItem()->data(Qt::UserRole).toString());
        }
        if (!path.isEmpty()) { info = QFileInfo(path); }
        if (info.isFile()) {
            qint64 sizeBytes = info.size();
            double size = sizeBytes;
            int byteType = 0;
            while (size > 1024 && byteType < 4) {
                size /= 1024;
                byteType++;
            }
            QStringList types = QStringList{"B", "KB", "MB", "GB", "TB"};
            QString ishidden = "No";
            if (isHidden(info.absoluteFilePath())) {
                ishidden = "Yes";
            }
            QString fileType = "";
            if (info.isDir()) {
                fileType = "Directory";
            }else {
                fileType = info.suffix();
            }
            propertiesMB->setText("Name: " + info.fileName() +
                "\nFile Type: " + fileType +
                "\nSize: " + QString::number(size) + " " + types[byteType] +
                "\nDirectory: " + info.absoluteFilePath() +
                "\nLast Modified: " + info.lastModified().toString() +
                "\nLast accessed: " + info.lastRead().toString() +
                "\nCreated on: " + info.birthTime().toString() +
                "\nOwner: " + info.owner() +
                "\nGroup: " + info.group() +
                "\nHidden: " + ishidden);
            propertiesMB->show();
        }else if (info.isDir() && !info.isSymLink()) {
            emit requestSize(info.absoluteFilePath());
            QString ishidden = "No";
            if (isHidden(info.absoluteFilePath())) {
                ishidden = "Yes";
            }
            QString fileType = "";
            if (info.isDir()) {
                fileType = "Directory";
            }else {
                fileType = info.suffix();
            }
            propertiesMB->setText("Name: " + info.fileName() +
                "\nFile Type: " + fileType +
                "\nSize: Calculating..." +
                "\nDirectory: " + info.absoluteFilePath() +
                "\nLast Modified: " + info.lastModified().toString() +
                "\nLast accessed: " + info.lastRead().toString() +
                "\nCreated on: " + info.birthTime().toString() +
                "\nOwner: " + info.owner() +
                "\nGroup: " + info.group() +
                "\nHidden: " + ishidden);
            propertiesMB->show();
            opProgress->setText("Calculating...");
            opProgress->show();
            cancelSearch->show();
        }
}

void MainWindow::openItem() {
    if (listView->hasFocus()) {
        changeDDir(listView->currentIndex());
    }else if (bookmarkList->hasFocus()) {
        QListWidgetItem *item = bookmarkList->currentItem();
        changeDirToItem(item);
        volumeList->clear();
        searchList->clear();
        volumeList->hide();
        searchList->hide();
        listView->show();
        listView->setFocus();
    }else if (volumeList->hasFocus()) {
        QListWidgetItem *item = volumeList->currentItem();
        changeDirToItem(item);
        resetView(volumeList);
    }else if (searchList->hasFocus()) {
        QListWidgetItem *item = searchList->currentItem();
        if (item == nullptr) {fail->show(); return; }
        QString path = item->data(Qt::UserRole).toString();
        QFileInfo info(path);
        changeDir(info.absolutePath());
        changeDir(info.absoluteFilePath());
        cancelSearch->hide();
        resetView(searchList);
    }
}

bool MainWindow::checkUrls(const QList<QUrl> &urls, const QString &path) {
    for (QUrl url : urls) {
        QFileInfo info(url.toLocalFile());
        if (info.absolutePath() == path) {
            pasteFail->setText("One or more of the selected files already exist in the target directory.");
            pasteFail->show();
            return false;
        }
    }
    return true;
}

void MainWindow::sendPasteRequests(const QString &path) {
    CopyType cType;
    const QMimeData *data = clipboard->mimeData();
    if (!data->hasUrls()) { fail->show(); return; }
    QList<QUrl> urls = data->urls();
    QList<QString> failedPaths;
    if (!data->hasFormat("x-special/gnome-copied-files") || data->data("x-special/gnome-copied-files").startsWith("copy")) {
        if (path.isEmpty()) {
            emit requestPaste(OperationHandler::CopyType::Copy, urls, model->filePath(listView->rootIndex()));
        }else {
            emit requestPaste(OperationHandler::CopyType::Copy, urls, path);
        }
    }else if (data->data("x-special/gnome-copied-files").startsWith("cut")) {
        if (path.isEmpty()) {
            if (!checkUrls(urls, model->filePath(listView->rootIndex()))) {
                return;
            }
            emit requestPaste(OperationHandler::CopyType::Cut, urls, model->filePath(listView->rootIndex()));
        }else {
            if (!checkUrls(urls, path)) {
                return;
            }
            emit requestPaste(OperationHandler::CopyType::Cut, urls, path);
        }
        clipboard->clear();
    }
}

void MainWindow::sendTrashRequests() {
    if (deleting) { return; }
    if (!trashing) {
        deleteList.clear();
        deleteList.append(listView->selectionModel()->selectedRows(0));
        deletePaths.clear();
        for (int i = 0; i < deleteList.size(); i++) {
            if (!deleteList.at(i).isValid()) { fail->show(); return; }
            deletePaths.append(model->filePath(deleteList.at(i)));
        }
    }
    if (deleteList.size() <= 0) { fail->show(); return; }
    if (!trashing && deleteList.size() == 1) {
        QString fileName = model->fileName(deleteList.at(0));
        deleteConfirm->setText("Move \"" + fileName + "\" to Trash? Press Delete again to confirm. Esc to cancel.");
        vlayout->insertWidget(1, deleteConfirm);
        deleteConfirm->show();
        trashing = true;
    }else if (!trashing && deleteList.size() > 1) {
        QString items = QString::number(deleteList.size());
        deleteConfirm->setText("Move " + items + " items to Trash? Press Delete again to confirm. Esc to cancel.");
        vlayout->insertWidget(1, deleteConfirm);
        deleteConfirm->show();
        trashing = true;
    }else if (!deleteList.isEmpty()) {
        emit requestTrash(deletePaths, FileOperations::TrashType::Trash);
        clearDeleteConfirm();
        trashing = false;
    }
}

void MainWindow::sendDeleteRequests() {
    if (trashing) { return; }
        if (!deleting) {
            deleteList.clear();
            deleteList.append(listView->selectionModel()->selectedRows(0));
            deletePaths.clear();
            for (int i = 0; i < deleteList.size(); i++) {
                if (!deleteList.at(i).isValid()) { fail->show(); return; }
                deletePaths.append(model->filePath(deleteList.at(i)));
            }
        }
        if (deleteList.size() <= 0) { fail->show(); return; }
        if (deleteList.size() == 1) { deleteInfo = QFileInfo(deletePaths.at(0)); }
        if (!deleteInfo.isSymLink() && deleteInfo.isDir() && !deleting && deleteList.size() == 1) {
            deleteConfirm->setText("Delete \"" + model->fileName(listView->currentIndex()) + "\" and all of its contents PERMANENTLY? Press Shift+Delete again to confirm. Esc to cancel.");
            deleteConfirm->setStyleSheet("color: #990000");
            vlayout->insertWidget(1, deleteConfirm);
            deleteConfirm->show();
            deleting = true;
        }else if ((deleteInfo.isSymLink() || deleteInfo.isFile()) && !deleting && deleteList.size() == 1) {
            deleteConfirm->setText("Delete \"" + model->fileName(listView->currentIndex()) + "\" PERMANENTLY? Press Shift+Delete again to confirm. Esc to cancel.");
            deleteConfirm->setStyleSheet("color: #990000");
            vlayout->insertWidget(1, deleteConfirm);
            deleteConfirm->show();
            deleting = true;
        }else if (!deleting && deleteList.size() > 1) {
            QString items = QString::number(deleteList.size());
            deleteConfirm->setText("Delete " + items + " items PERMANENTLY? Press Shift+Delete again to confirm. Esc to cancel.");
            deleteConfirm->setStyleSheet("color: #990000");
            vlayout->insertWidget(1, deleteConfirm);
            deleteConfirm->show();
            deleting = true;
        }else {
            emit requestTrash(deletePaths, FileOperations::TrashType::Delete);
            clearDeleteConfirm();
            deleting = false;
        }
}

void MainWindow::addBm() {
    QString path = model->filePath(listView->currentIndex());
    QFileInfo info(path);
    if (!info.exists()) { return; }
    if (indexOfBm(path) == -1) {
        int size = settings->beginReadArray("bookmarks/bookmarkData");
        settings->endArray();
        settings->beginWriteArray("bookmarks/bookmarkData", size + 1);
        settings->setArrayIndex(size);
        settings->setValue("name", info.fileName());
        settings->setValue("path", info.absoluteFilePath());
        settings->endArray();
        setupBookmarks();
    }
}

void MainWindow::removeBm() {
    QListWidgetItem *item = bookmarkList->currentItem();
    if (item == nullptr) { return; }
    QString itemPath = item->data(Qt::UserRole).toString();
    if (indexOfBm(itemPath) != -1) {
        int size = settings->beginReadArray("bookmarks/bookmarkData");
        settings->endArray();
        QStringList entries = QStringList();
        for (int i = 0; i < size; i++) {
            settings->beginReadArray("bookmarks/bookmarkData");
            settings->setArrayIndex(i);
            QString arPath = settings->value("path").toString();
            QString arName = settings->value("name").toString();
            settings->endArray();
            if (!(arPath == itemPath)) {
                entries.append(arName);
                entries.append(arPath);
            }
        }
        settings->remove("bookmarks/bookmarkData");
        settings->beginWriteArray("bookmarks/bookmarkData", size - 1);
        int n = 0;
        for (int i = 0; i < entries.size(); i += 2) {
            settings->setArrayIndex(n);
            settings->setValue("name", entries[i]);
            settings->setValue("path", entries[i + 1]);
            n++;
        }
        settings->endArray();
        setupBookmarks();
    }
}

bool MainWindow::isSameSystem(const QList<QUrl> &urls, const QString &destPath) {
    bool sameSystem = true;
    QStorageInfo destSt(destPath);
    for (int i = 0; i < urls.size(); i++) {
        QStorageInfo sourceSt(urls[i].toLocalFile());
        if (sourceSt.device() != destSt.device()) {
            sameSystem = false;
        }
    }
    return sameSystem;
}

bool MainWindow::dirContains(const QString &sourcePath, const QString &destPath) {
    bool contains = false;
    QString path = sourcePath;
    while (!(path == "/")) {
        QFileInfo info(path);
        if (path == destPath) {
            contains = true;
            break;
        }
        path = info.absolutePath();
    }
    return contains;
}

bool MainWindow::checkToBool(Qt::CheckState state) {
    if (state == Qt::Checked) {
        return true;
    }else if (state == Qt::Unchecked) {
        return false;
    }else {
        return false;
    }
}

Qt::CheckState MainWindow::boolToCheck(bool state) {
    if (state) {
        return Qt::Checked;
    }else {
        return Qt::Unchecked;
    }
}

void MainWindow::displayHidden() {
    model->setFilter(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System);
    showHidden = true;
    settings->setValue("showHidden", showHidden);
    setupBookmarks();
}

void MainWindow::hideHidden() {
    model->setFilter(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::System);
    showHidden = false;
    settings->setValue("showHidden", showHidden);
    setupBookmarks();
}

void MainWindow::displayAllVolumes() {
    volumeList->clear();
    settings->setValue("volumes/showAll", true);
    showAllVolumes = settings->value("volumes/showAll", false).toBool();
    displayMountedDrives();
}

void MainWindow::hideVolumes() {
    volumeList->clear();
    settings->setValue("volumes/showAll", false);
    showAllVolumes = settings->value("volumes/showAll", false).toBool();
    displayMountedDrives();
}

void MainWindow::displayBookmarks() {
    bookmarkList->show();
    bookmarkTitle->show();
    hlayout->setStretchFactor(bookmarkLayout, 1);
    showBookmarks = true;
    settings->setValue("bookmarks/showBookmarks", showBookmarks);
}

void MainWindow::hideBookmarks() {
    bookmarkList->hide();
    bookmarkTitle->hide();
    hlayout->setStretchFactor(bookmarkLayout, 0);
    showBookmarks = false;
    settings->setValue("bookmarks/showBookmarks", showBookmarks);
}

void MainWindow::handleDroppedFiles(QList<QUrl> urls, QPoint pos) {
    QModelIndex index = listView->indexAt(pos);
    QFileInfo info(model->filePath(index));
    if (!index.isValid()) {
        bool sameDir = false;
        for (int i = 0; i < urls.size(); i++) {
            QFileInfo info(urls[i].toLocalFile());
            if (dirContains(info.absoluteFilePath(), model->filePath(listView->rootIndex()))) {
                sameDir = true;
            }
        }
        if (sameDir) { return; }
        bool sameSystem = isSameSystem(urls, model->filePath(listView->rootIndex()));
        if (sameSystem) {
            pasteDroppedFiles(urls, CopyType::Cut);
        }else {
            pasteDroppedFiles(urls, CopyType::Copy);
        }
    }else if (info.isDir()) {
        bool sameDir = false;
        for (int i = 0; i < urls.size(); i++) {
            QFileInfo urlInfo(urls[i].toLocalFile());
            if (dirContains(info.absoluteFilePath(), urlInfo.absoluteFilePath())) {
                sameDir = true;
            }
        }
        if (sameDir) { return; }
        bool sameSystem = isSameSystem(urls, info.absoluteFilePath());
        if (sameSystem) {
            pasteDroppedFiles(urls, CopyType::Cut, info.absoluteFilePath());
        }else {
            pasteDroppedFiles(urls, CopyType::Copy, info.absoluteFilePath());
        }
        listView->setCurrentIndex(index);
    }
}

void MainWindow::changeTab(int index) {
    tabs->setCurrentIndex(index);
    listView = qobject_cast<SakuyaListView *>(tabs->widget(index));
    pathBar->setText(model->filePath(listView->rootIndex()));
}

void MainWindow::removeTab(int index) {
    if (index == 0) { return; }
    listView = qobject_cast<SakuyaListView *>(tabs->widget(index-1));
    tabs->widget(index)->deleteLater();
    tabs->removeTab(index);
    tabsPaths.removeAt(index-1);
    listView->setFocus();
}

void MainWindow::createTab() {
    tabsPaths.append(model->filePath(listView->rootIndex()));
    QFileInfo info(model->filePath(listView->rootIndex()));
    SakuyaListView *view = new SakuyaListView(this);
    setupFileView(view, model->filePath(listView->rootIndex()));
    tabs->addTab(view, info.fileName());
    listView->setFocus();
    QModelIndex index = model->index(0, 0, listView->rootIndex());
    listView->selectionModel()->setCurrentIndex(index, QItemSelectionModel::ClearAndSelect);
}

QByteArray MainWindow::createCopyArray(QList<QUrl> urls, CopyType type) {
    QByteArray array;
    if (type == CopyType::Copy) {
        array = QByteArray("copy\n");
    }else if (type == CopyType::Cut) {
        array = QByteArray("cut\n");
    }
    for (int i = 0; i < urls.size(); i++) {
        array.append(urls[i].toEncoded() + "\n");
    }
    return array;
}

void MainWindow::pasteDroppedFiles(QList<QUrl> urls, CopyType type, const QString &path) {
    const QMimeData *oldData = clipboard->mimeData();
    QMimeData *data = new QMimeData();
    data->setUrls(oldData->urls());
    QByteArray backupArray = createCopyArray(oldData->urls(), type);
    data->setData("x-special/gnome-copied-files", backupArray);
    QMimeData *clipData = new QMimeData();
    clipData->setUrls(urls);
    QByteArray array = createCopyArray(urls, type);
    clipData->setData("x-special/gnome-copied-files", array);
    clipboard->setMimeData(clipData);
    if (path.isEmpty()) {
        sendPasteRequests();
    }else {
        sendPasteRequests(path);
    }
    clipboard->setMimeData(data);
}

void MainWindow::updateSelect() {
    if (upPath.isEmpty()) {
        QModelIndex index = model->index(0, 0, listView->rootIndex());
        listView->selectionModel()->setCurrentIndex(index, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
    }else {
        QModelIndex index = model->index(upPath);
        if (index.isValid()) {
            listView->selectionModel()->setCurrentIndex(index, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
            upPath.clear();
        }
    }
}

void MainWindow::changeDir(const QString &path) {
    QFileInfo info(path);
    if (!info.exists()) { pathBar->setText(model->filePath(listView->rootIndex())); return;}
    QModelIndex index = model->index(path);
    if (!index.isValid()) { pathBar->setText(model->filePath(listView->rootIndex())); return; }
    if (!info.isReadable()) {
        pathBar->setText(model->filePath(listView->rootIndex()));
        accessDenied->show();
        return;
    }
    if (info.isDir()) {
        listView->setRootIndex(index);
        pathBar->setText(model->filePath(index));
        updateSelect();
    }else {
        QByteArray array = QUrl::fromLocalFile(info.absoluteFilePath()).toEncoded();
        bool open = g_app_info_launch_default_for_uri(array.constData(), nullptr, nullptr);
        bool start = false;
        if (!open && info.isExecutable()) {
            start = QProcess::startDetached(info.absoluteFilePath());
        }
        if (!open && !start) {
            openFail->show();
        }
    }
}

void MainWindow::changeDDir(const QModelIndex &index) {
    if (!index.isValid()) { return; }
    changeDir(model->filePath(index));
}

void MainWindow::namingF(NewType type) {
    if (type == NewType::Folder) {
        nameBar->setPlaceholderText("New Folder Name...");
        nameBar->setText("New Folder");
        insertNameBar();
        MainWindow::type = type;
    }else if (type == NewType::File) {
        nameBar->setPlaceholderText("New File Name...");
        nameBar->setText("New Text File.txt");
        insertNameBar();
        MainWindow::type = type;
    }else if (type == NewType::Rename) {
        QModelIndex index = listView->currentIndex();
        if (!index.isValid()) { return; }
        nameBar->setPlaceholderText("New Name...");
        nameBar->setText(model->fileName(index));
        insertNameBar();
        MainWindow::type = type;
    }else if (type == NewType::Bookmark) {
        QListWidgetItem *item = bookmarkList->currentItem();
        if (item == nullptr) { return; }
        nameBar->setPlaceholderText("New Name...");
        nameBar->setText(item->text());
        insertNameBar();
        MainWindow::type = type;
        itemToRename = item;
    }else if (type == NewType::BookmarkPath) {
        QListWidgetItem *item = bookmarkList->currentItem();
        if (item == nullptr) { return; }
        nameBar->setPlaceholderText("New Path...");
        nameBar->setText(item->data(Qt::UserRole).toString());
        insertNameBar();
        MainWindow::type = type;
        itemToRename = item;
    }else if (type == NewType::TabName) {
        int index = tabs->currentIndex();
        if (index == -1) { return; }
        nameBar->setPlaceholderText("New Name...");
        nameBar->setText(tabs->tabText(index));
        insertNameBar();
        MainWindow::type = type;
        tabToAlter = index;
    }
}
// Handles both the logic for CTRL C and CTRL X.
void MainWindow::ctrlCX(CopyType type) {
    QModelIndexList indexes = listView->selectionModel()->selectedRows(0);
    if (indexes.size() <= 0) { fail->show(); return; }
    QList<QUrl> urls;
    for (int i = 0; i < indexes.size(); i++) {
        QModelIndex index = indexes[i];
        if (!index.isValid()) { return; }
        QString path = model->filePath(index);
        urls.append(QUrl::fromLocalFile(path));
    }
    QMimeData *clipData = new QMimeData();
    clipData->setUrls(urls);
    QByteArray array;
    if (type == CopyType::Copy) {
        array = QByteArray("copy\n");
    }else if (type == CopyType::Cut) {
        array = QByteArray("cut\n");
    }
    for (int i = 0; i < urls.size(); i++) {
        array.append(urls[i].toEncoded() + "\n");
    }
    clipData->setData("x-special/gnome-copied-files", array);
    clipboard->setMimeData(clipData);
}

void MainWindow::displayMountedDrives() {
    QList<QStorageInfo> drives = QStorageInfo::mountedVolumes();
    if (!showAllVolumes) {
        for (int i = 0; i < drives.size(); i++) {
            if (((checkRootPath(drives[i].rootPath()) && drives[i].isReady() && drives[i].isValid())
                || settings->value("volumes/volumePaths", QStringList()).toStringList().contains(drives[i].rootPath()))
                && !settings->value("volumes/hidePaths", QStringList()).toStringList().contains(drives[i].rootPath())) {
                createItem(drives[i].rootPath(), volumeList);
                }
        }
    }else {
        for (int i = 0; i < drives.size(); i++) {
            if (drives[i].isValid() && drives[i].isReady()) {
                createItem(drives[i].rootPath(), volumeList);
            }
        }
    }
    volumeList->show();
    volumeList->setFocus();
    volumeList->setCurrentItem(volumeList->itemAt(0, 0));
}

void MainWindow::clearWidgets() {
    volumeList->clear();
    searchList->clear();
    volumeList->hide();
    searchList->hide();
    nameBar->hide();
    searchBar->hide();
    pathBar->setText(model->filePath(listView->rootIndex()));
    opHandler->requestCancel();
    searchHandler->requestCancel();
    cancelOp->hide();
    cancelSearch->hide();
    listView->show();
    listView->setFocus();
}

int MainWindow::indexOfBm(const QString &path) {
    int size = settings->beginReadArray("bookmarks/bookmarkData");
    for (int i = 0; i < size; i++) {
        settings->setArrayIndex(i);
        QString bmPath = settings->value("path").toString();
        if (bmPath == path) {
            settings->endArray();
            return i;
        }
    }
    settings->endArray();
    return -1;
}

void MainWindow::renameBookmark(NewType type, const QString &newName) {
    if (type != NewType::Bookmark && type != NewType::BookmarkPath) { return; }
    QString itPath = itemToRename->data(Qt::UserRole).toString();
    int index = indexOfBm(itPath);
    if (index == -1) { return; }
    int size = settings->beginReadArray("bookmarks/bookmarkData");
    settings->endArray();
    settings->beginWriteArray("bookmarks/bookmarkData", size);
    settings->setArrayIndex(index);
    if (type == NewType::Bookmark) {
        settings->setValue("name", newName);
    }else if (type == NewType::BookmarkPath) {
        settings->setValue("path", newName);
    }
    settings->endArray();
    setupBookmarks();
    bookmarkList->setCurrentRow(index);
    bookmarkList->setFocus();
}

bool MainWindow::isHidden(QString path) {
    bool hidden = false;
    while (!(path == "/")) {
        QFileInfo info(path);
        if (info.isHidden()) {
            hidden = true;
            break;
        }
        path = info.absolutePath();
    }
    return hidden;
}

void MainWindow::setupModelConnections() {
    QObject::connect(model, &QFileSystemModel::directoryLoaded, this, [this](const QString &loadedPath) {
        if (loadedPath == model->filePath(listView->rootIndex())) {
            initSorting = true;
        }
    });
    QObject::connect(model, &QAbstractItemModel::layoutChanged, this, [this]() {
        if (!initSorting) { return; }
        updateSelect();
        initSorting = false;
    });
}

void MainWindow::setupConnections() {
    QObject::connect(pathBar, &QLineEdit::returnPressed, this, [this]() {
        changeDir(pathBar->text());
        listView->setFocus();
    });
    QObject::connect(nameBar, &QLineEdit::returnPressed, this, [this]() {
        QString path = model->filePath(listView->rootIndex());
        QString newFName = nameBar->text();
        nameBar->hide();
        listView->setFocus();
        if (!newFName.trimmed().isEmpty() && !newFName.contains('/') && type == NewType::Folder && newFName != "." && newFName != "..") {
            newFName = FileOperations::handleFileCollision(path, newFName);
            if (!fileOp.newFolder(path, newFName)) {
                newFolderFail->show();
            }
        }else if (!newFName.trimmed().isEmpty() && !newFName.contains('/') && type == NewType::File && newFName != "." && newFName != "..") {
            newFName = FileOperations::handleFileCollision(path, newFName);
            if (!fileOp.newFile(path, newFName)) {
                newFolderFail->show();
            }
        }else if (!newFName.trimmed().isEmpty() && !newFName.contains('/') && type == NewType::Rename && newFName != "." && newFName != "..") {
            QFileInfo info(renamePath);
            if (info.fileName() == newFName) { return; }
            newFName = FileOperations::handleFileCollision(path, newFName);
            if (!fileOp.renameF(renamePath, newFName)) {
                newFolderFail->show();
            }
        }else if (type == NewType::Bookmark) {
            renameBookmark(type, newFName);
        }else if (type == NewType::BookmarkPath) {
            QFileInfo info(newFName);
            if (!info.isDir() || !info.exists() || info.isSymLink() || newFName == "." || newFName == "..") {
                nameBar->show();
                nameBar->setFocus();
                nameBar->setStyleSheet("border: 1px solid #FF0000;");
                return;
            }
            renameBookmark(type, newFName);
        }else if (type == NewType::TabName) {
            tabs->setTabText(tabToAlter, newFName);
        }else {
            newFolderFail->show();
        }
    });
    QObject::connect(listView, &QListView::doubleClicked, this, [this](QModelIndex index) {
        changeDir(model->filePath(index));
    });
    QObject::connect(rightP, &QShortcut::activated, this, [this]() {
        openItem();
    });
    QObject::connect(leftP, &QShortcut::activated, this, [this]() {
        if (listView->isVisible()) {
            QDir directory(model->filePath(listView->rootIndex()));
            upPath = directory.absolutePath();
            if (directory.cdUp()) {
                changeDir(directory.absolutePath());
            }
        }
    });
    QObject::connect(ctrlF, &QShortcut::activated, this, [this]() {
        pathBar->setFocus();
    });
    QObject::connect(esc, &QShortcut::activated, this, [this]() {
        if (pathBar->hasFocus()) {
            listView->setFocus();
            pathBar->setText(model->filePath(listView->rootIndex()));
        }else if (nameBar->hasFocus()) {
            listView->setFocus();
            nameBar->hide();
        }else if (deleteConfirm->isVisible()) {
            trashing = false;
            deleting = false;
            deleteConfirm->hide();
            deleteConfirm->setStyleSheet("color: #4DA6FF");
            deletePaths.clear();

            deleteList.clear();
        }else if (searchBar->isVisible()) {
            searchBar->hide();
            listView->setFocus();
        }else if (volumeList->hasFocus()) {
            volumeList->hide();
            volumeList->clear();
        }else if (searchList->hasFocus()) {
            searchList->hide();
            searchList->clear();
        }
    });
    QObject::connect(F1, &QShortcut::activated, this, [this]() {
        help->show();
    });
    QObject::connect(ctrlShiftN, &QShortcut::activated, this, [this]() {
        if (!nameBar->isVisible()) {
            namingF(NewType::Folder);
        }
    });
    QObject::connect(ctrlN, &QShortcut::activated, this, [this]() {
        if (!nameBar->isVisible()) {
            namingF(NewType::File);
        }
    });
    QObject::connect(F2, &QShortcut::activated, this, [this]() {
        if (!nameBar->isVisible()) {
            if (listView->hasFocus()) {
                renamePath = model->filePath(listView->currentIndex());
                namingF(NewType::Rename);
            }else if (bookmarkList->hasFocus()) {
                namingF(NewType::Bookmark);
            }
        }
    });
    QObject::connect(del, &QShortcut::activated, this, [this]() {
        sendTrashRequests();
    });
    QObject::connect(shiftDel, &QShortcut::activated, this, [this]() {
        sendDeleteRequests();
    });
    QObject::connect(ctrlH, &QShortcut::activated, this, [this]() {
        if (!showHidden) {
            displayHidden();
        }else {
            hideHidden();
        }
    });
    QObject::connect(ctrlC, &QShortcut::activated, this, [this]() {
        ctrlCX(CopyType::Copy);
    });
    QObject::connect(ctrlX, &QShortcut::activated, this, [this]() {
        ctrlCX(CopyType::Cut);
    });
    QObject::connect(ctrlV, &QShortcut::activated, this, [this]() {
        sendPasteRequests();
    });
    QObject::connect(ctrlShiftD, &QShortcut::activated, this, [this]() {
        if (!volumeList->isVisible()) {
            displayMountedDrives();
        }else {
            volumeList->hide();
            volumeList->clear();
            listView->setFocus();
        }
    });
    QObject::connect(ctrlA, &QShortcut::activated, this, [this]() {
        if (volumeList->isVisible()) {
            if (!showAllVolumes) {
                displayAllVolumes();
            }else {
                hideVolumes();
            }
        }
    });
    QObject::connect(space, &QShortcut::activated, this, [this]() {
        if (settings->value("volumes/showAll").toBool() && volumeList->isVisible()) {
            QListWidgetItem *item = volumeList->currentItem();
            if (item == nullptr) { fail->show(); return;}
            QString path = item->data(Qt::UserRole).toString();
            if (!volumePaths.contains(path) && !hidePaths.contains(path) && !checkRootPath(path)) {
                volumePaths.append(path);
                settings->setValue("volumes/volumePaths", volumePaths);
            }
            if (hidePaths.contains(path)) {
                qsizetype i = hidePaths.indexOf(path);
                hidePaths.removeAt(i);
                settings->setValue("volumes/hidePaths", hidePaths);
            }
        }else if (!settings->value("volumes/showAll").toBool() && volumeList->isVisible()) {
            QListWidgetItem *item = volumeList->currentItem();
            if (item == nullptr) { fail->show(); return;}
            QString path = item->data(Qt::UserRole).toString();
            QList<QStorageInfo> drives = QStorageInfo::mountedVolumes();
            QStringList rootPaths;
            for (int i = 0; i < drives.size(); i++) {
                rootPaths.append(drives[i].rootPath());
            }
            if (volumePaths.contains(path)) {
                qsizetype i = volumePaths.indexOf(path);
                volumePaths.removeAt(i);
                settings->setValue("volumes/volumePaths", volumePaths);
                volumeList->clear();
                displayMountedDrives();
            }else if (!volumePaths.contains(path) && rootPaths.contains(path)) {
                hidePaths.append(path);
                settings->setValue("volumes/hidePaths", hidePaths);
                volumeList->clear();
                displayMountedDrives();
            }
        }
    });
    QObject::connect(opHandlerThread, &QThread::finished, opHandler, &QObject::deleteLater);
    QObject::connect(searchThread, &QThread::finished, searchHandler, &QObject::deleteLater);
    QObject::connect(this, &MainWindow::requestPaste, opHandler, &OperationHandler::pasteFiles);
    QObject::connect(opHandler, &OperationHandler::filesPasted, this, [this](OperationHandler::CopyType cType, bool success, const QStringList& paths, const QString &destPath) {
        if (!success && !paths.isEmpty()) {
            QList<QUrl> failedUrls;
            for (int i = 0; i < paths.size(); i++) {
                failedUrls.append(QUrl::fromLocalFile(paths[i]));
            }
            QMimeData *fails = new QMimeData();
            fails->setUrls(failedUrls);
            promptPasteRetry->exec();
            if (promptPasteRetry->clickedButton() == promptPasteY) {
                emit requestPaste(cType, failedUrls, destPath);
            }
        }else if (!success && paths.isEmpty()) {
            fail->show();
        }
        opProgress->hide();
        cancelOp->hide();
        opBar->hide();
    });
    QObject::connect(opHandler, &OperationHandler::progressMade, this, [this](int filesDone, int filesTotal) {
        QString fD = QString::number(filesDone);
        if (filesTotal == 0) { filesTotal = 1; }
        QString fT = QString::number(filesTotal);
        int per = (filesDone * 100) / filesTotal;
        QString percent = QString::number(per);
        opBar->setRange(0, 100);
        opBar->setValue(per);
        opProgress->setText(fD + " files out of " + fT + " total. " + percent + "%");
        opProgress->show();
        cancelOp->show();
        opBar->show();
    });
    QObject::connect(cancelOp, &QPushButton::clicked, this, [this]() {
        opHandler->requestCancel();
    });
    QObject::connect(this, &MainWindow::requestTrash, opHandler, &OperationHandler::trashFiles);
    QObject::connect(opHandler, &OperationHandler::trashed, this, [this](bool success) {
        if (!success) {
            trashFail->show();
        }
        opProgress->hide();
        cancelOp->hide();
        opBar->hide();
        updateSelect();
    });
    QObject::connect(ctrlShiftF, &QShortcut::activated, this, [this]() {
        if (!searchBar->isVisible()) {
            vlayout->insertWidget(1, searchBar);
            searchBar->clear();
            searchBar->show();
            searchBar->setFocus();
        }else {
            searchBar->hide();
        }
    });
    QObject::connect(searchBar, &QLineEdit::returnPressed, this, [this]() {
        QString name = searchBar->text();
        QString path = model->filePath(listView->rootIndex());
        emit requestSearch(showHidden, path, name);
        vlayout->addWidget(cancelSearch);
        cancelSearch->show();
    });
    QObject::connect(this, &MainWindow::requestSearch, searchHandler, &SearchHandler::searchDir);
    QObject::connect(searchHandler, &SearchHandler::resultsFound, this, [this](const QStringList& results) {
        searchList->show();
        searchList->setFocus();
        searchBar->hide();
        cancelSearch->hide();
        QStringList directories;
        QStringList files;
        QList<QListWidgetItem> dirList;
        QList<QListWidgetItem> fileList;
        for (int i = 0; i < results.size(); i++) {
            QFileInfo info = QFileInfo(results[i]);
            if (!info.exists()) {
                fail->show();
                return;
            }
            if (info.isDir() || (info.isSymLink() && !info.isFile())) {
                directories.append(info.absoluteFilePath());
            }else {
                files.append(info.absoluteFilePath());
            }
        }
        dirList = createAndSort(directories);
        fileList = createAndSort(files);
        for (int i = 0; i < dirList.size(); i++) {
            QListWidgetItem *item = new QListWidgetItem(dirList.at(i));
            // Add item only accepts a pointer to an item, so one must be created.
            searchList->addItem(item);
        }
        for (int i = 0; i < fileList.size(); i++) {
            QListWidgetItem *item = new QListWidgetItem(fileList.at(i));
            searchList->addItem(item);
        }
        searchList->setCurrentItem(searchList->itemAt(0, 0));
    });
    QObject::connect(altX, &QShortcut::activated, this, [this]() {
        clearWidgets();
    });
    QObject::connect(cancelSearch, &QPushButton::clicked, this, [this]() {
        searchHandler->requestCancel();
        opProgress->hide();
        cancelSearch->hide();
        if (searchList->isVisible()) { clearWidgets(); }
    });
    QObject::connect(altEnter, &QShortcut::activated, this, [this]() {
        displayProperties();
    });
    QObject::connect(this, &MainWindow::requestSize, searchHandler, &SearchHandler::getDirSize);
    QObject::connect(searchHandler, &SearchHandler::sizeResult, this, [this](qint64 sizeBytes, const QString &path) {
        cancelSearch->hide();
        opProgress->hide();
        QFileInfo info(path);
        double size = sizeBytes;
        int byteType = 0;
        while (size > 1024 && byteType < 4) {
            size /= 1024;
            byteType++;
        }
        QString sizeSt = QString::number(size, 'f', 2);
        QStringList types = QStringList{"B", "KB", "MB", "GB", "TB"};
        QString ishidden = "No";
        if (isHidden(info.absoluteFilePath())) {
            ishidden = "Yes";
        }
        QString fileType = "";
        if (info.isDir()) {
            fileType = "Directory";
        }else {
            fileType = info.suffix();
        }
        propertiesMB->setText("Name: " + info.fileName() +
            "\nFile Type: " + fileType +
            "\nSize: " + sizeSt + " " + types[byteType] +
            "\nDirectory: " + info.absoluteFilePath() +
            "\nLast Modified: " + info.lastModified().toString() +
            "\nLast accessed: " + info.lastRead().toString() +
            "\nCreated on: " + info.birthTime().toString() +
            "\nOwner: " + info.owner() +
            "\nGroup: " + info.group() +
            "\nHidden: " + ishidden);
        propertiesMB->show();
    });
    QObject::connect(F5, &QShortcut::activated, this, [this]() {
        QString path = model->filePath(listView->rootIndex());
        QFileSystemModel *oldModel = model;
        model = new QFileSystemModel(this);
        model->setRootPath(QDir::homePath());
        listView->setModel(model);
        listView->setRootIndex(model->index(path));
        if (showHidden) {
            model->setFilter(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System);
        }else {
            model->setFilter(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::System);
        }
        oldModel->deleteLater();
        setupModelConnections();
        updateSelect();
        setupBookmarks();
        nameBar->hide();
        nameBar->clear();
    });
    QObject::connect(ctrlB, &QShortcut::activated, this, [this]() {
        if (listView->hasFocus()) {
            addBm();
        }else if (bookmarkList->hasFocus()) {
            removeBm();
        }
    });
    QObject::connect(ctrlShiftB, &QShortcut::activated, this, [this]() {
        if (bookmarkList->isVisible()) {
            hideBookmarks();
        }else {
            displayBookmarks();
        }
    });
    QObject::connect(ctrlRight, &QShortcut::activated, this, [this]() {
        if (volumeList->isVisible()) {
            volumeList->setFocus();
        }else if (searchList->isVisible()) {
            searchList->setFocus();
        }else {
            listView->setFocus();
        }
    });
    QObject::connect(ctrlLeft, &QShortcut::activated, this, [this]() {
        bookmarkList->setFocus();
    });
    QObject::connect(ctrlUp, &QShortcut::activated, this, [this]() {
        if (bookmarkList->hasFocus()) {
            QListWidgetItem *item = bookmarkList->currentItem();
            if (item == nullptr) { return; }
            QString path = item->data(Qt::UserRole).toString();
            int index = indexOfBm(path);
            if (index == -1 || index == 0) { return; }
            int size = settings->beginReadArray("bookmarks/bookmarkData");
            settings->setArrayIndex(index-1);
            QString name1 = settings->value("name").toString();
            QString path1 = settings->value("path").toString();
            settings->endArray();
            settings->beginWriteArray("bookmarks/bookmarkData", size);
            settings->setArrayIndex(index);
            settings->setValue("name", name1);
            settings->setValue("path", path1);
            settings->setArrayIndex(index-1);
            settings->setValue("name", item->text());
            settings->setValue("path", path);
            settings->endArray();
            setupBookmarks();
            bookmarkList->setCurrentRow(index - 1);
            bookmarkList->setFocus();
        }
    });
    QObject::connect(ctrlDown, &QShortcut::activated, this, [this]() {
        if (bookmarkList->hasFocus()) {
            int size = settings->beginReadArray("bookmarks/bookmarkData");
            settings->endArray();
            QListWidgetItem *item = bookmarkList->currentItem();
            if (item == nullptr) { return; }
            QString path = item->data(Qt::UserRole).toString();
            int index = indexOfBm(path);
            if (index == -1 || index >= size - 1) { return; }
            settings->beginReadArray("bookmarks/bookmarkData");
            settings->setArrayIndex(index+1);
            QString name1 = settings->value("name").toString();
            QString path1 = settings->value("path").toString();
            settings->endArray();
            settings->beginWriteArray("bookmarks/bookmarkData", size);
            settings->setArrayIndex(index);
            settings->setValue("name", name1);
            settings->setValue("path", path1);
            settings->setArrayIndex(index+1);
            settings->setValue("name", item->text());
            settings->setValue("path", path);
            settings->endArray();
            setupBookmarks();
            bookmarkList->setCurrentRow(index + 1);
            bookmarkList->setFocus();
        }
    });
    QObject::connect(shiftF2, &QShortcut::activated, this, [this]() {
        if (bookmarkList->hasFocus() && !nameBar->isVisible()) {
            namingF(NewType::BookmarkPath);
        }
    });
    QObject::connect(properties, &QAction::triggered, this, [this]() {
        displayProperties(rightClickedPath);
    });
    QObject::connect(rename, &QAction::triggered, this, [this]() {
        if (!nameBar->isVisible()) {
            if (listView->hasFocus()) {
                renamePath = rightClickedPath;
                namingF(NewType::Rename);
            }else if (bookmarkList->hasFocus()) {
                namingF(NewType::Bookmark);
            }
        }
    });
    QObject::connect(this, &QWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
        if (bookmarkList->hasFocus()) {
            if (bookmarkList->currentItem() == nullptr) { return; }
            rightClickedPath = bookmarkList->currentItem()->data(Qt::UserRole).toString();
        }else if (listView->hasFocus()) {
            rightClickedPath = model->filePath(listView->currentIndex());
        }
        contextMenu->clear();
        if (listView->hasFocus()) {
            QModelIndexList list = listView->selectionModel()->selectedRows(0);
            if (list.isEmpty()) {
                contextMenu->addAction(newFolder);
                contextMenu->addAction(newFile);
                contextMenu->addAction(paste);
                contextMenu->addAction(properties);
                contextMenu->addAction(newTab);
                rightClickedPath = model->filePath(listView->rootIndex());
            }else if (list.size() == 1) {
                contextMenu->addAction(open);
                contextMenu->addMenu(openWithMenu);
                contextMenu->addAction(copy);
                contextMenu->addAction(cut);
                contextMenu->addAction(rename);
                contextMenu->addAction(trash);
                contextMenu->addAction(permanentDelete);
                contextMenu->addAction(properties);
                contextMenu->addAction(addBookmark);
                QFileInfo info(rightClickedPath);
                if (info.suffix() == "zip") {
                    contextMenu->addAction(unzip);
                }
            }else if (list.size() > 1) {
                contextMenu->addAction(copy);
                contextMenu->addAction(cut);
                contextMenu->addAction(trash);
                contextMenu->addAction(permanentDelete);
            }
        }else if (bookmarkList->hasFocus()) {
            contextMenu->addAction(rename);
            contextMenu->addAction(changeBookmarkPath);
            contextMenu->addAction(removeBookmark);
        }
        contextMenu->exec(QCursor::pos());
    });
    QObject::connect(open, &QAction::triggered, this, [this]() {
        openItem();
    });
    QObject::connect(copy, &QAction::triggered, this, [this]() {
        ctrlCX(CopyType::Copy);
    });
    QObject::connect(cut, &QAction::triggered, this, [this]() {
        ctrlCX(CopyType::Cut);
    });
    QObject::connect(paste, &QAction::triggered, this, [this]() {
        sendPasteRequests();
    });
    QObject::connect(trash, &QAction::triggered, this, [this]() {
        sendTrashRequests();
    });
    QObject::connect(permanentDelete, &QAction::triggered, this, [this]() {
        sendDeleteRequests();
    });
    QObject::connect(newFolder, &QAction::triggered, this, [this]() {
        if (!nameBar->isVisible()) {
            namingF(NewType::Folder);
        }
    });
    QObject::connect(newFile, &QAction::triggered, this, [this]() {
        if (!nameBar->isVisible()) {
            namingF(NewType::File);
        }
    });
    QObject::connect(removeBookmark, &QAction::triggered, this, [this]() {
        removeBm();
    });
    QObject::connect(addBookmark, &QAction::triggered, this, [this]() {
        addBm();
    });
    QObject::connect(changeBookmarkPath, &QAction::triggered, this, [this]() {
        if (!nameBar->isVisible()) {
            namingF(NewType::BookmarkPath);
        }
    });
    QObject::connect(newTab, &QAction::triggered, this, [this]() {
        createTab();
    });
    QObject::connect(unzip, &QAction::triggered, this, [this]() {
        QProcess p = QProcess();
        p.setWorkingDirectory(model->filePath(listView->rootIndex()));
        p.startDetached("unzip " + rightClickedPath);
    });
    QObject::connect(openWithMenu, &QMenu::aboutToShow, this, [this]() {
        QList<QAction*> actionList = openWithMenu->actions();
        for (int i = 0; i < actionList.size(); i++) {
            delete actionList[i];
        }
        QMimeDatabase database = QMimeDatabase();
        QMimeType type = database.mimeTypeForFile(rightClickedPath);
        QString typeName = type.name();
        QByteArray array = typeName.toLocal8Bit();
        const char *lcl8bitName = array.constData();
        GList *gList = g_app_info_get_all_for_type(lcl8bitName);
        int size = g_list_length(gList);
        if (size <= 0) { return; }
        for (int i = 0; i < size; i++) {
            GAppInfo *appInfo = G_APP_INFO(g_list_nth_data(gList, i));
            g_object_ref(appInfo);
            QAction *action = new QAction(QString::fromLocal8Bit(g_app_info_get_display_name(appInfo)), openWithMenu);
            openWithMenu->addAction(action);
            QObject::connect(action, &QAction::triggered, this, [appInfo, this]() {
                QByteArray pathArray = rightClickedPath.toLocal8Bit();
                const char *lcl8bitPath = pathArray.constData();
                GFile *file(g_file_new_for_path(lcl8bitPath));
                GList *fileList = nullptr;
                fileList = g_list_append(fileList, file);
                GError *error = NULL;
                gboolean result = g_app_info_launch(appInfo, fileList, nullptr, &error);
                if (!result) {
                    fail->show();
                    if (error != NULL) {
                        g_error_free(error);
                    }
                }
                g_list_free(fileList);
                g_object_unref(file);
            });
            QObject::connect(action, &QAction::destroyed, this, [appInfo]() {
                g_object_unref(appInfo);
            });
        }
        g_list_free_full(gList, g_object_unref);
    });
    QObject::connect(listView, &SakuyaListView::filesDropped, this, [this](QList<QUrl> urls, QPoint pos) {
        handleDroppedFiles(urls, pos);
    });
    QObject::connect(F8, &QShortcut::activated, this, [this]() {
        if (settingsMenu->isVisible()) {
            settingsMenu->close();
        }else {
            displayingSettings = true;
            showBookmarksCheck->setCheckState(boolToCheck(showBookmarks));
            showHiddenCheck->setCheckState(boolToCheck(showHidden));
            showAllVolumesCheck->setCheckState(boolToCheck(showAllVolumes));
            hideHeaderCheck->setCheckState(boolToCheck(hideHeader));
            hideNameCheck->setCheckState(boolToCheck(hideName));
            hideFileSizeCheck->setCheckState(boolToCheck(hideFileSize));
            hideFileTypeCheck->setCheckState(boolToCheck(hideFileType));
            hideDateModifiedCheck->setCheckState(boolToCheck(hideDateModified));
            displayingSettings = false;
            settingsMenu->show();
        }
    });
    QObject::connect(showHiddenCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState state) {
        if (displayingSettings) { return; }
        if (state == Qt::Checked) {
            displayHidden();
        }else if (state == Qt::Unchecked) {
            hideHidden();
        }
    });
    QObject::connect(showAllVolumesCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState state) {
        if (displayingSettings) { return; }
        if (volumeList->isVisible()) {
            if (state == Qt::Checked) {
                displayAllVolumes();
            }else if (state == Qt::Unchecked) {
                hideVolumes();
            }
        }else {
            if (state == Qt::Checked) {
                settings->setValue("volumes/showAll", true);
                showAllVolumes = settings->value("volumes/showAll", false).toBool();
            }else if (state == Qt::Unchecked) {
                settings->setValue("volumes/showAll", false);
                showAllVolumes = settings->value("volumes/showAll", false).toBool();
            }
        }
    });
    QObject::connect(showBookmarksCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState state) {
        if (displayingSettings) { return; }
        if (state == Qt::Checked) {
            displayBookmarks();
        }else if (state == Qt::Unchecked) {
            hideBookmarks();
        }
    });
    QObject::connect(blasphemousCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState state) {
        if (state == Qt::Checked) {
            sakuya->hide();
            blasphemous = true;
            settings->setValue("blasphemous", blasphemous);
        }else if (state == Qt::Unchecked) {
            sakuya->show();
            blasphemous = false;
            settings->setValue("blasphemous", blasphemous);
        }
    });
    QObject::connect(enableTabsCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState state) {
        if (state == Qt::Checked) {
            enableTabs = true;
            settings->setValue("tabs/enableTabs", enableTabs);
        }else if (state == Qt::Unchecked) {
            enableTabs = false;
            settings->setValue("tabs/enableTabs", enableTabs);
        }
    });
    QObject::connect(hideHeaderCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState state) {
        if (displayingSettings) { return; }
        if (state == Qt::Checked) {
            hideHeader = true;
            listView->setHeaderHidden(hideHeader);
            settings->setValue("header/showHeader", hideHeader);
        }else if (state == Qt::Unchecked) {
            hideHeader = false;
            listView->setHeaderHidden(hideHeader);
            settings->setValue("header/showHeader", hideHeader);
        }
    });
    QObject::connect(hideNameCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState state) {
        if (displayingSettings) { return; }
        if (state == Qt::Checked) {
            hideName = true;
            listView->setColumnHidden(0, hideName);
            settings->setValue("header/hideName", hideName);
        }else if (state == Qt::Unchecked) {
            hideName = false;
            listView->setColumnHidden(0, hideName);
            settings->setValue("header/hideName", hideName);
        }
    });
    QObject::connect(hideFileSizeCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState state) {
        if (displayingSettings) { return; }
        if (state == Qt::Checked) {
            hideFileSize = true;
            listView->setColumnHidden(1, hideFileSize);
            settings->setValue("header/hideSize", hideFileSize);
        }else if (state == Qt::Unchecked) {
            hideFileSize = false;
            listView->setColumnHidden(1, hideFileSize);
            settings->setValue("header/hideSize", hideFileSize);
        }
    });
    QObject::connect(hideFileTypeCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState state) {
        if (displayingSettings) { return; }
        if (state == Qt::Checked) {
            hideFileType = true;
            listView->setColumnHidden(2, hideFileType);
            settings->setValue("header/hideType", hideFileType);
        }else if (state == Qt::Unchecked) {
            hideFileType = false;
            listView->setColumnHidden(2, hideFileType);
            settings->setValue("header/hideType", hideFileType);
        }
    });
    QObject::connect(hideDateModifiedCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState state) {
        if (displayingSettings) { return; }
        if (state == Qt::Checked) {
            hideDateModified = true;
            listView->setColumnHidden(3, hideDateModified);
            settings->setValue("header/hideDate", hideDateModified);
        }else if (state == Qt::Unchecked) {
            hideDateModified = false;
            listView->setColumnHidden(3, hideDateModified);
            settings->setValue("header/hideDate", hideDateModified);
        }
    });
    QObject::connect(sortOptions, &QComboBox::currentIndexChanged, this, [this](int index) {
        if (index == 0) {
            model->sort(0, Qt::AscendingOrder);
            settings->setValue("sortStyle", index);
        }else if (index == 1) {
            model->sort(0, Qt::DescendingOrder);
            settings->setValue("sortStyle", index);
        }else if (index == 2) {
            model->sort(1, Qt::AscendingOrder);
            settings->setValue("sortStyle", index);
        }else if (index == 3) {
            model->sort(1, Qt::DescendingOrder);
            settings->setValue("sortStyle", index);
        }else if (index == 4) {
            model->sort(3, Qt::AscendingOrder);
            settings->setValue("sortStyle", index);
        }else if (index == 5) {
            model->sort(3, Qt::DescendingOrder);
            settings->setValue("sortStyle", index);
        }else if (index == 6) {
            model->sort(2, Qt::AscendingOrder);
            settings->setValue("sortStyle", index);
        }else if (index == 7) {
            model->sort(2, Qt::DescendingOrder);
            settings->setValue("sortStyle", index);
        }
    });
    if (enableTabs) {
        QObject::connect(tabs, &QTabWidget::tabBarClicked, this, [this](int index) {
            changeTab(index);
        });
        QObject::connect(tabBar, &QWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
            int index = tabBar->tabAt(pos);
            tabToAlter = index;
            if (index == -1) { return; }
            contextMenu->clear();
            contextMenu->addAction(renameTab);
            contextMenu->addAction(deleteTab);
            contextMenu->exec(QCursor::pos());
        });
    }
    QObject::connect(renameTab, &QAction::triggered, this, [this]() {
        namingF(NewType::TabName);
    });
    QObject::connect(deleteTab, &QAction::triggered, this, [this]() {
        if (tabToAlter != 0) {
            removeTab(tabToAlter);
        }
    });
    QObject::connect(ctrlT, &QShortcut::activated, this, [this]() {
        createTab();
    });
    QObject::connect(ctrlW, &QShortcut::activated, this, [this]() {
        int index = tabs->currentIndex();
        if (index != 0) {
            removeTab(index);
        }
    });
    QObject::connect(ctrlTab, &QShortcut::activated, this, [this]() {
        int index = tabs->currentIndex() + 1;
        if (index >= tabs->count()) { return; }
        changeTab(index);
    });
    QObject::connect(ctrlShiftTab, &QShortcut::activated, this, [this]() {
        int index = tabs->currentIndex() - 1;
        if (index < 0) { return; }
        changeTab(index);
    });
    QObject::connect(opHandler, &OperationHandler::failure, this, [this](QString error) {
        pasteFail->setText("The operation could not be performed, or may have been only partially completed.\n" + error);
        pasteFail->show();
    });
    QObject::connect(opHandler, &OperationHandler::collisionFound, this, [this](QString path) {
        collisionText->setText("File already exists in directory. What should be done?\nPath: " + path);
        collisionMenu->show();
    });
    QObject::connect(collisionMenu, &QDialog::finished, this, [this]() {
        if (collisionOptions->currentIndex() == 0) {
            opHandler->setHandleType(OperationHandler::HandleType::Both);
        }else if (collisionOptions->currentIndex() == 1) {
            opHandler->setHandleType(OperationHandler::HandleType::Replace);
        }else if (collisionOptions->currentIndex() == 2) {
            opHandler->setHandleType(OperationHandler::HandleType::Skip);
        }else if (collisionOptions->currentIndex() == 3) {
            opHandler->setHandleType(OperationHandler::HandleType::SkipAll);
        }
        opHandler->pause();
    });
    QObject::connect(collisionChoiceSelected, &QPushButton::clicked, this, [this]() {
        collisionMenu->close();
    });
    QObject::connect(altF12, &QShortcut::activated, this, [this]() {
        qWarning() << "This is a developer debug shortcut.";
    });
}

MainWindow::MainWindow(char *argv[], QWidget *parent) : QWidget(parent),
settings(new QSettings("Cirno Lover Software", "SakuyaExplorer")),
showHidden(settings->value("showHidden", false).toBool()),
showAllVolumes(settings->value("volumes/showAll", false).toBool()),
showBookmarks(settings->value("bookmarks/showBookmarks", true).toBool()),
blasphemous(settings->value("blasphemous", false).toBool()),
enableTabs(settings->value("tabs/enableTabs", false).toBool()),
hideHeader(settings->value("header/showHeader", true).toBool()),
hideName(settings->value("header/hideName", false).toBool()),
hideFileSize(settings->value("header/hideSize", false).toBool()),
hideFileType(settings->value("header/hideType", true).toBool()),
hideDateModified(settings->value("header/hideDate", false).toBool()),
volumePaths(settings->value("volumes/volumePaths", QStringList()).toStringList()),
hidePaths(settings->value("volumes/hidePaths", QStringList()).toStringList()),
bookmarkPaths(settings->value("bookmarks/bookmarkPaths", QStringList()).toStringList()),
sortStyleIndex(settings->value("sortStyle", 0).toInt()),
pathBar(new QLineEdit(QDir::homePath(), this)),
nameBar(new QLineEdit(this)),
searchBar(new QLineEdit(this)),
opBar(new QProgressBar(this)),
sakuya(new QLabel("Huh? Where did Sakuya go?", this)),
helpL(new QLabel("F1: Help.", this)),
deleteConfirm(new QLabel(this)),
opProgress(new QLabel("PLACEHOLDER", this)),
bookmarkTitle(new QLabel("Bookmarks", this)),
sortStyleOptionsHeader(new QLabel("File sorting style: ")),
collisionText(new QLabel("File already exists in directory. What should be done?")),
accessText(new QLabel("Error: Protected file.")),
help(new QMessageBox(this)),
openFail(new QMessageBox(this)),
newFolderFail(new QMessageBox(this)),
trashFail(new QMessageBox(this)),
fail(new QMessageBox(this)),
promptPasteRetry(new QMessageBox(this)),
propertiesMB(new QMessageBox(this)),
bookmarkFail(new QMessageBox(this)),
pasteFail(new QMessageBox(this)),
settingsMenu(new QDialog(this)),
collisionMenu(new QDialog(this)),
accessDenied(new QDialog(this)),
showHiddenCheck(new QCheckBox()),
showAllVolumesCheck(new QCheckBox()),
showBookmarksCheck(new QCheckBox()),
blasphemousCheck(new QCheckBox()),
enableTabsCheck(new QCheckBox()),
hideHeaderCheck(new QCheckBox()),
hideNameCheck(new QCheckBox()),
hideFileSizeCheck(new QCheckBox()),
hideFileTypeCheck(new QCheckBox()),
hideDateModifiedCheck(new QCheckBox()),
sortOptions(new QComboBox()),
collisionOptions(new QComboBox()),
cancelOp(new QPushButton("Cancel", this)),
cancelSearch(new QPushButton("Cancel", this)),
collisionChoiceSelected(new QPushButton("Select")),
volumeList(new QListWidget(this)),
searchList(new QListWidget(this)),
bookmarkList(new QListWidget(this)),
itemToRename(new QListWidgetItem()),
opHandlerThread(new QThread(this)),
searchThread(new QThread(this)),
properties(new QAction()),
rename(new QAction()),
open(new QAction()),
copy(new QAction()),
cut(new QAction()),
paste(new QAction()),
trash(new QAction()),
permanentDelete(new QAction()),
newFolder(new QAction()),
newFile(new QAction()),
removeBookmark(new QAction()),
addBookmark(new QAction()),
changeBookmarkPath(new QAction()),
newTab(new QAction()),
renameTab(new QAction()),
deleteTab(new QAction()),
unzip(new QAction()),
tabs(new QTabWidget(this)),
opHandler(new OperationHandler()),
searchHandler(new SearchHandler()),
fileOp(FileOperations()) {
    hideWidgets();
    setupFileDisplay();
    if (argv[1] != nullptr) {
        args = QString::fromLocal8Bit(argv[1]);
        acceptArgs(args);
    }
    setupLayout();
    setupSakuya();
    setupShortcuts();
    setupMessageBoxes();
    setupClipboard();
    setupModelConnections();
    setupThreads();
    setupBookmarks();
    setupContextMenus();
    setupDialogs();
    if (enableTabs) {
        tabs->addTab(listView, "Home");
        setupTabs();
    }else {
        tabs->hide();
        ctrlW->setEnabled(false);
    }
    setupConnections();
    listView->setDragEnabled(true);
    listView->setAcceptDrops(true);
    listView->setDragDropMode(QAbstractItemView::DragDrop);
    listView->setDropIndicatorShown(true);
    if (!showBookmarks) {
        bookmarkList->hide();
        bookmarkTitle->hide();
        hlayout->setStretchFactor(bookmarkLayout, 0);
    }
    resize(1100, 600);
    setWindowTitle("SakuyaExplorer");
    setStyleSheet("QWidget { background-color: #000000; } "
                  "QLabel { color: #2B7FFF; } "
                  "QLineEdit { color: #990000; border: 1px solid #990000; } "
                  "QTreeView { color: #2B7FFF; border: 1px solid #2B7FFF; } "
                  "QPushButton { color: #2B7FFF; border: 1px solid #2B7FFF; }"
                  "QTreeView::item { border-bottom: 1px solid #990000; }"
                  "QTreeView::item:selected:active { background-color: #4DA6FF; }"
                  "QTreeView::item:selected:!active { background-color: #4DA6CC; }"
                  "QMenu { border: 1px solid #990000; }"
                  "QMenu::item { color: #2B7FFF; border-bottom: 1px solid #990000; }"
                  "QMenu::item:selected { color: #FFFFFF; background-color: #4DA6FF; }"
                  "QCheckBox { color: #2B7FFF; }"
                  "QCheckBox::indicator { border: 1px solid #990000; }"
                  "QCheckBox::indicator:checked { image: url(\"" + QCoreApplication::applicationDirPath() + "/Media/checkmark.svg\"); }"
                  "QComboBox { color: #2B7FFF; }"
                  "QTabBar { color: #2B7FFF; }"
                  "QListWidget { color: #2B7FFF; border: 1px solid #2B7FFF; }"
                  "QListWidget::item { border-bottom: 1px solid #990000; }"
                  "QListWidget::item:selected { background-color: #4DA6FF; }"
                  "QHeaderView::section { color: #2B7FFF; border: none; border-right: 1px solid #2B7FFF; border-bottom: 1px solid #2B7FFF; background-color: #000000; }"
                  );
    bookmarkTitle->setStyleSheet("color: #2B7FFF; border-top: 1px solid #2B7FFF; border-right: 1px solid #2B7FFF; border-left: 1px solid #2B7FFF;");
    if (blasphemous) {
        sakuya->hide();
    }
    listView->setFocus();
}

MainWindow::~MainWindow() {
    opHandler->requestCancel();
    searchHandler->requestCancel();
    opHandlerThread->quit();
    searchThread->quit();
    opHandlerThread->wait();
    searchThread->wait();
}