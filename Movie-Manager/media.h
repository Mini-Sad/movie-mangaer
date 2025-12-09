#ifndef MEDIA_H
#define MEDIA_H

#include "mediainfo.h"
#include "userreview.h"

class Media
{
public:
    /**
     * @brief Constructeur de média
     */
    Media();
    ~Media();

private:
    MediaInfo info;
    UserReview review;
};

#endif // MEDIA_H
