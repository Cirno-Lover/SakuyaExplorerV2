//
// Created by Cirno Lover on 10/7/26.
//
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QString>
#include <QFileSystemModel>
#include <QModelIndex>
#include <QListView>
#include <QDir>
#include <QFont>
#include <QFileInfo>
#include <QShortcut>
#include <QKeySequence>
#include <QPushButton>
#include <QMessageBox>
#include <QPixmap>
#include <QResizeEvent>
#include <QSizePolicy>
#include <QDebug>

#include "MainWindow.h"

void MainWindow::setupLayout() {
    QVBoxLayout* vlayout = new QVBoxLayout(this);
    QHBoxLayout* hlayout = new QHBoxLayout();

    vlayout->addWidget(pathBar);
    vlayout->addLayout(hlayout);
    vlayout->addWidget(instructions);
    hlayout->addWidget(listView);
    hlayout->addWidget(sakuya);

    hlayout->setContentsMargins(4, 4, 4 ,4);
    hlayout->setSpacing(0);
}

void MainWindow::setupFileDisplay() {
    model = new QFileSystemModel(this);
    model->setRootPath(QDir::homePath());
    listView = new QListView(this);
    listView->setModel(model);
    listView->setRootIndex(model->index(QDir::homePath()));
    listView->setViewMode(QListView::ListMode);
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
}

void MainWindow::setupShortcuts() {
    rightP = new QShortcut(QKeySequence("right"), this);
    leftP = new QShortcut(QKeySequence("left"), this);
    rightP->setContext(Qt::WindowShortcut);
    leftP->setContext(Qt::WindowShortcut);
}

void MainWindow::setupMessageBoxes() {
    help->setText("Double Click or press Right Arrow to enter a directory.\nLeft arrow to go up a directory.\nEnter a directory into the path bar at the top to go directly to it.");
    help->setWindowTitle("Help");
}

void MainWindow::changeDir(const QString &path) {
    QFileInfo info(path);
    if (!info.exists() || !info.isDir() || !info.isReadable()) { pathBar->setText(model->filePath(listView->rootIndex())); return;}
    QModelIndex index = model->index(path);
    if (!index.isValid()) { pathBar->setText(model->filePath(listView->rootIndex())); return; }
    listView->setRootIndex(index);
    pathBar->setText(model->filePath(index));
}

void MainWindow::changeDDir(const QModelIndex &index) {
    if (!index.isValid()) { return; }
    changeDir(model->filePath(index));
}

void MainWindow::setupConnections() {
    QObject::connect(pathBar, &QLineEdit::returnPressed, this, [this]() {
        changeDir(pathBar->text());
    });
    QObject::connect(listView, &QListView::doubleClicked, this, &MainWindow::changeDDir);
    QObject::connect(rightP, &QShortcut::activated, this, [this]() {
        changeDDir(listView->currentIndex());
    });
    QObject::connect(instructions, &QPushButton::clicked, this, [this]() {
        help->show();
    });
    QObject::connect(leftP, &QShortcut::activated, this, [this]() {
        QDir directory(model->filePath(listView->rootIndex()));
        if (directory.cdUp()) {
            changeDir(directory.absolutePath());
        }
    });
}

MainWindow::MainWindow(QWidget *parent) : QWidget(parent),
pathBar(new QLineEdit(QDir::homePath(), this)),
sakuya(new QLabel("PLACEHOLDER", this)),
instructions(new QPushButton("?", this)),
help(new QMessageBox(this)) {
    setupFileDisplay();
    setupLayout();
    setupSakuya();
    setupShortcuts();
    setupMessageBoxes();
    setupConnections();
    resize(900, 600);
    setWindowTitle("SakuyaExplorer");
    setStyleSheet("QWidget { background-color: #000000; } "
                  "QLabel { color: #8DB6FF; } "
                  "QLineEdit { color: #990000; border: 1px solid #990000; } "
                  "QListView { color: #8DB6FF; border: 1px solid #8DB6FF; } "
                  "QPushButton { color: #8DB6FF; border: 1px solid #4D60FF; }"
                  );
}