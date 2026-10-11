//
// Created by Cirno Lover on 10/7/26.
//

#ifndef SAKUYAEXPLORERV2_MAINWINDOW_H
#define SAKUYAEXPLORERV2_MAINWINDOW_H
#include <QWidget>
#include <QPixmap>

class QShortcut;
class QKeySequence;
class QLineEdit;
class QLabel;
class QString;
class QFileSystemModel;
class QListView;
class QModelIndex;
class QPushButton;
class QMessageBox;
class QResizeEvent;

class MainWindow : public QWidget {
    QLineEdit *pathBar;
    QPixmap sak{"./Media/Sakuya.png"};
    QLabel *sakuya;
    QPushButton *instructions;
    QFileSystemModel *model;
    QListView *listView;
    QShortcut *rightP;
    QShortcut *leftP;
    QMessageBox *help;
    void setupLayout();
    void setupFileDisplay();
    void setupSakuya();
    void setupShortcuts();
    void setupConnections();
    void setupMessageBoxes();
public:
    void changeDir(const QString &path);
    void changeDDir(const QModelIndex &index);
    MainWindow(QWidget *parent = nullptr);
protected:
    void resizeEvent(QResizeEvent *event) override;
};


#endif //SAKUYAEXPLORERV2_MAINWINDOW_H
