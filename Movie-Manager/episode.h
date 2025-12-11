#ifndef EPISODE_H
#define EPISODE_H

#include "mediainfo.h"
#include "userreview.h"
#include "person.h"

#include <string>

class Episode
{
public:
    Episode(int number, std::string name, MediaInfo info, UserReview review, Person actors, Person directors, Person cameo);

private:
    int number;
    std::string name; // ??? cf media info
    MediaInfo info; // TODO modif le constructeur pour
    UserReview review;
    Person actors; // TODO : liste de pointeur (shared_ptr ptet) pour économie de mémoire
    Person directors; // same
    Person cameo; // same
};

#endif // EPISODE_H
