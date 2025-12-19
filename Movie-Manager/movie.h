#ifndef MOVIE_H
#define MOVIE_H

#include "media.h"
#include "person.h"

#include <string>
#include <vector>

class Movie : public Media
{
public:
    /**
     * Valued constructor
     * @param name the name of the movie
     */
    Movie(std::string name);

    // Methods on the attributes

    /**
     * Add an actor to the list of actors
     * @param newActor the new actor to add
     */
    void addActor(Person &newActor);

    /**
     * Remove an actor from the list of actors
     * @param actorToRemove the actor to remove
     */
    void removeActor(Person &actorToRemove);

    /**
     * Add a director to the list of directors
     * @param newDirector the new director to add
     */
    void addDirector(Person &newDirector);

    /**
     * Remove an director from the list of directors
     * @param directorToRemove the director to remove
     */
    void removeDirector(Person &directorToRemove);

    /**
     * Add a cameo to the list of cameos
     * @param newCameo the new cameo to add
     */
    void addCameo(Person &newCameo);

    /**
     * Remove a cameo from the list of cameos
     * @param cameoToRemove the cameo to remove
     */
    void removeCameo(Person &cameoToRemove);

private:
    /**
     * Actors of the movie
     */
    std::vector<Person*> actors;

    /**
     * Directors of the movie
     */
    std::vector<Person*> directors;

    /**
     * Cameo in the movie
     */
    std::vector<Person*> cameos;
};

#endif // MOVIE_H
