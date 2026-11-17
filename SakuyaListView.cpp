//
// Created by Cirno Lover on 11/11/26.
//
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QWidget>
#include <QMimeData>
#include <QList>
#include <QUrl>
#include <QDebug>

#include "SakuyaListView.h"

bool SakuyaListView::isValidDrag(const QMimeData *data) {
    if (!data->hasUrls()) { return false; }
    QList<QUrl> urls = data->urls();
    if (urls.isEmpty()) { return false; }
    bool valid = true;
    for (int i = 0; i < urls.size(); i++) {
        if (!urls[i].isLocalFile()) {
            valid = false;
            break;
        }
    }
    return valid;
}

void SakuyaListView::dragEnterEvent(QDragEnterEvent *event) {
    const QMimeData *data = event->mimeData();
    bool valid = isValidDrag(data);
    if (valid && (event->possibleActions() & Qt::CopyAction)) {
        event->setDropAction(Qt::CopyAction);
        event->accept();
    }else {
        event->ignore();
    }
}

void SakuyaListView::dragMoveEvent(QDragMoveEvent *event) {
    const QMimeData *data = event->mimeData();
    bool valid = isValidDrag(data);
    if (valid && (event->possibleActions() & Qt::CopyAction)) {
        event->setDropAction(Qt::CopyAction);
        event->accept();
    }else {
        event->ignore();
    }
}

void SakuyaListView::dropEvent(QDropEvent *event) {
    const QMimeData *data = event->mimeData();
    bool valid = isValidDrag(data);
    if (valid && (event->possibleActions() & Qt::CopyAction)) {
        QList<QUrl> urls = data->urls();
        emit filesDropped(urls, event->position().toPoint());
        event->setDropAction(Qt::CopyAction);
        event->accept();
    }else {
        event->ignore();
    }
}

SakuyaListView::SakuyaListView(QWidget *parent) : QTreeView(parent) {}