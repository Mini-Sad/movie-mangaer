#include "movie.h"
#include <algorithm> // for std::remove

Movie::Movie(const std::string& name, std::chrono::year_month_day releaseDate)
    : Media(name, releaseDate), actors(), directors(), cameos()
{
}

// Actor management
void Movie::addActor(PersonPtr newActor) {
    if (newActor) { // Null check
        actors.push_back(newActor);
    }
}

void Movie::removeActor(PersonPtr actorToRemove) {
    actors.erase(
        std::remove(actors.begin(), actors.end(), actorToRemove),
        actors.end()
    );
}

// Director management
void Movie::addDirector(PersonPtr newDirector) {
    if (newDirector) {
        directors.push_back(newDirector);
    }
}

void Movie::removeDirector(PersonPtr directorToRemove) {
    directors.erase(
        std::remove(directors.begin(), directors.end(), directorToRemove),
        directors.end()
    );
}

// Cameo management
void Movie::addCameo(PersonPtr newCameo) {
    if (newCameo) {
        cameos.push_back(newCameo);
    }
}

void Movie::removeCameo(PersonPtr cameoToRemove) {
    cameos.erase(
        std::remove(cameos.begin(), cameos.end(), cameoToRemove),
        cameos.end()
    );
}
