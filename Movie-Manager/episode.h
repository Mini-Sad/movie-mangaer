#ifndef EPISODE_H
#define EPISODE_H

#include "mediainfo.h"
#include "userreview.h"
#include "person.h"

#include <string>
#include <chrono>
#include <vector>

class Episode
{
public:
    Episode(int number, std::string name, std::string description, std::chrono::year_month_day releaseDate);

private:
    int number;
    MediaInfo info;
    UserReview review;
    std::vector<Person> actors; // TODO : liste de pointeur (shared_ptr ptet) pour économie de mémoire
    std::vector<Person> directors; // same
    std::vector<Person> cameo; // same
};

#endif // EPISODE_H
