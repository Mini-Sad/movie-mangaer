#include "serie.h"

Serie::Serie(const std::string& name, std::chrono::year_month_day releaseDate)
    : Media(name, releaseDate), seasons()
{
}

void Serie::addSeason(const Season& newSeason) {
    seasons.push_back(newSeason);
}

void Serie::removeSeason(int seasonNumber) {
    seasons.erase(
        std::remove_if(seasons.begin(), seasons.end(),
                       [seasonNumber](const Season& s) {
                           return s.getNumber() == seasonNumber;
                       }),
        seasons.end()
    );
}
