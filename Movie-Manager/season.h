#ifndef SEASON_H
#define SEASON_H

#include "contentinfo.h"
#include "episode.h"

#include <string>
#include <chrono>
#include <vector>

class Season
{
public:
    Season(int number, const std::string& name, std::chrono::year_month_day releaseDate);

    // Getters
    int getNumber() const { return number; }
    const std::string& getName() const { return info.getName(); }
    std::chrono::year_month_day getReleaseDate() const { return info.getReleaseDate(); }
    const std::vector<Episode>& getEpisodes() const { return episodes; }

    // Episode management
    void addEpisode(const Episode& newEpisode);
    void removeEpisode(int episodeNumber);

private:
    int number;
    ContentInfo info;
    std::vector<Episode> episodes;
};

#endif // SEASON_H
