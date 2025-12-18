#ifndef MOVIEMANAGER_H
#define MOVIEMANAGER_H

#include <QAbstractListModel>

class MovieManager : public QAbstractListModel
{
    Q_OBJECT
public:
    MovieManager(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
private:

};

#endif // MOVIEMANAGER_H
