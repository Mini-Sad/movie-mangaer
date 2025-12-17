#ifndef MOVIE_H
#define MOVIE_H

#include "media.h"
#include "person.h"

#include <string>
#include <chrono>
#include <vector>

class Movie : public Media
{
public:
    Movie(std::string name, std::chrono::year_month_day releaseDate);

    void addActor(Person newActor);
    void removeActor(Person actorToRemove);

    void addDirector(Person newDirector);
    void removeDirector(Person directorToRemove);

    void addCameo(Person newCameo);
    void removeCameo(Person cameoToRemove);
private:
    std::vector<Person> actors; // TODO liste de vecteur puisq'une personne peut se retrouver dans plusieurs média
    std::vector<Person> directors;
    std::vector<Person> cameo;
};

#endif // MOVIE_H
