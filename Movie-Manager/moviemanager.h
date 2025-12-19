#ifndef MOVIEMANAGER_H
#define MOVIEMANAGER_H

#include "media.h"
#include "person.h"

#include <QAbstractListModel>
#include <vector>
#include <memory>

class MovieManager : public QAbstractListModel
{
    Q_OBJECT
public:
    MovieManager(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    // QVariant headerDate(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    // bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    // Qt::ItemFlags flags(const QModelIndex &index) const override;
    // bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;
    // bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;

private:
    std::vector<std::unique_ptr<Media>> medias;
    std::vector<std::unique_ptr<Person>> people;
};

#endif // MOVIEMANAGER_H
