#include "season.h"
#include <algorithm>

Season::Season(int number, const std::string& name, std::chrono::year_month_day releaseDate)
    : number(number), info(name, releaseDate), episodes()
{
}

void Season::addEpisode(const Episode& newEpisode) {
    episodes.push_back(newEpisode);
}

void Season::removeEpisode(int episodeNumber) {
    episodes.erase(
        std::remove_if(episodes.begin(), episodes.end(),
                       [episodeNumber](const Episode& e) {
                           return e.getNumber() == episodeNumber;
                       }),
        episodes.end()
    );
}
