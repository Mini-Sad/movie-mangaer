#ifndef MEDIAINFO_H
#define MEDIAINFO_H

#include <QString>
#include <QDate>

class MediaInfo
{
public:
    MediaInfo();
private:
    QString name;
    QString description;
    QDate releaseDate;
};

#endif // MEDIAINFO_H
