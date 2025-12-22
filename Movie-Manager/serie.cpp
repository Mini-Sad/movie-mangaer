#include "serie.h"
#include <algorithm>
#include <set>

Serie::Serie(const std::string& name, std::chrono::year_month_day releaseDate)
    : Media(name, releaseDate)
    , seasons()
{}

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

Season* Serie::getSeason(int seasonNumber) {
    auto it = std::find_if(seasons.begin(), seasons.end(),
                           [seasonNumber](const Season& s) {
                               return s.getNumber() == seasonNumber;
                           });

    return (it != seasons.end()) ? &(*it) : nullptr;
}

int Serie::getTotalEpisodeCount() const {
    int total = 0;
    for (const auto& season : seasons) {
        total += season.getEpisodeCount();
    }
    return total;
}

int Serie::getTotalWatchedEpisodes() const {
    int watched = 0;
    for (const auto& season : seasons) {
        watched += season.getWatchedCount();
    }
    return watched;
}

float Serie::getOverallProgress() const {
    int total = getTotalEpisodeCount();
    if (total == 0) return 0.0f;
    return static_cast<float>(getTotalWatchedEpisodes()) / total;
}

std::vector<PersonPtr> Serie::getAllActors() const {
    std::set<PersonPtr> uniqueActors;

    for (const auto& season : seasons) {
        for (const auto& episode : season.getEpisodes()) {
            for (const auto& actor : episode.getActors()) {
                uniqueActors.insert(actor);
            }
        }
    }

    return std::vector<PersonPtr>(uniqueActors.begin(), uniqueActors.end());
}

std::vector<PersonPtr> Serie::getAllDirectors() const {
    std::set<PersonPtr> uniqueDirectors;

    for (const auto& season : seasons) {
        for (const auto& episode : season.getEpisodes()) {
            for (const auto& director : episode.getDirectors()) {
                uniqueDirectors.insert(director);
            }
        }
    }

    return std::vector<PersonPtr>(uniqueDirectors.begin(), uniqueDirectors.end());
}

bool Serie::hasSeason(int number) const {
    for (const auto& s : seasons) {
        if (s.getNumber() == number) return true;
    }
    return false;
}

int Serie::getNextSeasonNumber() const {
    if (seasons.empty()) return 1;

    int maxNum = 0;
    for (const auto& s : seasons) {
        if (s.getNumber() > maxNum) maxNum = s.getNumber();
    }
    return maxNum + 1;
}
