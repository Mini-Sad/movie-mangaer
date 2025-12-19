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

private:
    std::vector<std::unique_ptr<Media>> medias;
    std::vector<std::unique_ptr<Person>> people;
};

#endif // MOVIEMANAGER_H
