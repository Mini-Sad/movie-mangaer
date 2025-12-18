#ifndef MOVIE_H
#define MOVIE_H

#include "media.h"
#include "person.h"

#include <string>
#include <chrono>
#include <vector>
#include <memory>

class Movie : public Media
{
public:
    Movie(const std::string& name, std::chrono::year_month_day releaseDate);

    // Getters
    const std::vector<PersonPtr>& getActors() const { return actors; }
    const std::vector<PersonPtr>& getDirectors() const { return directors; }
    const std::vector<PersonPtr>& getCameos() const { return cameos; }

    // Actor management
    void addActor(PersonPtr newActor);
    void removeActor(PersonPtr actorToRemove);

    // Director management
    void addDirector(PersonPtr newDirector);
    void removeDirector(PersonPtr directorToRemove);

    // Cameo management
    void addCameo(PersonPtr newCameo);
    void removeCameo(PersonPtr cameoToRemove);

private:
    std::vector<PersonPtr> actors;
    std::vector<PersonPtr> directors;
    std::vector<PersonPtr> cameos;
};

#endif // MOVIE_H
