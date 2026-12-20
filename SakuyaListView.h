//
// Created by Cirno Lover on 11/11/26.
//

#ifndef SAKUYAEXPLORERV2_SAKUYALISTVIEW_H
#define SAKUYAEXPLORERV2_SAKUYALISTVIEW_H
#include <QTreeView>
#include <QList>
#include <QPoint>
#include <QUrl>

class SakuyaListView : public QTreeView {
    Q_OBJECT
    bool isValidDrag(const QMimeData *data);
public:
    SakuyaListView(QWidget *parent = nullptr);
protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dropEvent(QDropEvent *event) override;
signals:
    void filesDropped(QList<QUrl> urls, QPoint pos);
};


#endif //SAKUYAEXPLORERV2_SAKUYALISTVIEW_H
