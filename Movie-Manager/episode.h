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
    Episode(int number, std::string name);

private:
    int number;
    ContentInfo info;
    UserReview review;
    std::vector<Person*> actors;
    std::vector<Person*> directors;
    std::vector<Person*> cameo;
};

#endif // EPISODE_H
