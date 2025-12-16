#ifndef EPISODE_H
#define EPISODE_H

#include "contentinfo.h"
#include "userreview.h"
#include "person.h"

#include <string>
#include <vector>

class Episode
{
public:
    Episode(int number, std::string name, ContentInfo info, UserReview review);

private:
    int number;
    std::string name; // ??? cf media info
    ContentInfo info; // TODO modif le constructeur pour
    UserReview review;
    std::vector<Person> actors; // TODO : liste de pointeur (shared_ptr ptet) pour économie de mémoire
    std::vector<Person> directors; // same
    std::vector<Person> cameo; // same
};

#endif // EPISODE_H
