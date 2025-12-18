#include "episode.h"

Episode::Episode(int number, const std::string& name, std::chrono::year_month_day releaseDate)
    : number(number), info(name, releaseDate), review(), actors(), directors(), cameos()
{
}

void Episode::addActor(PersonPtr actor) {
    if (actor) actors.push_back(actor);
}

void Episode::addDirector(PersonPtr director) {
    if (director) directors.push_back(director);
}

void Episode::addCameo(PersonPtr cameo) {
    if (cameo) cameos.push_back(cameo);
}
