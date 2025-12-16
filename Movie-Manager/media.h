#ifndef MEDIA_H
#define MEDIA_H

#include "mediainfo.h"
#include "userreview.h"

#include <string>
#include <chrono> // for the release date
#include <vector>

enum Genre {
    ACTION,
    ADVENTURE,
    ANIMATION,
    COMEDY,
    CRIME,
    DOCUMENTARY,
    DRAMA,
    FAMILY,
    FANTASY,
    HISTORY,
    HORROR,
    MUSICAL,
    MYSTERY,
    ROMANCE,
    SCIFI,
    TV_MOVIE,
    THRILLER,
    WAR,
    WESTERN,
};

class Media
{
public:
    Media(std::string name, std::string description, std::chrono::year_month_day releaseDate, ViewState state, std::optional<int> rating, std::string comment, Genre genres, std::string tags);

protected:
    MediaInfo info;
    UserReview review;
    Genre genres; // TODO liste de genre
    std::string tags; // TODO liste de tags
};

#endif // MEDIA_H
