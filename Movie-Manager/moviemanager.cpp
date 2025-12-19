#include "moviemanager.h"
#include "media.h"

#include <QAbstractListModel>
#include <vector>
#include <memory>

MovieManager::MovieManager(QObject *parent)
    : QAbstractListModel(parent)
{

}

int MovieManager::rowCount(const QModelIndex &parent) const
{
    return 0;
}

QVariant MovieManager::data(const QModelIndex &index, int role) const
{
    return {};
}




