#ifndef SERIEH
#define SERIEH

#include "media.h"
#include "season.h"
#include <string>
#include <chrono>
#include <vector>
#include <memory>

using PersonPtr = std::shared_ptr<Person>;

class Serie : public Media {
public:
    Serie(const std::string& name, std::chrono::year_month_day releaseDate);
    bool hasSeason(int number) const;
    int getNextSeasonNumber() const; // Returns max season number + 1

    // Getters
    const std::vector<Season>& getSeasons() const { return seasons; }
    int getSeasonCount() const { return static_cast<int>(seasons.size()); }
    int getTotalEpisodeCount() const;
    int getTotalWatchedEpisodes() const;
    float getOverallProgress() const; // 0.0-1.0

    // Season management
    void addSeason(const Season& newSeason);
    void removeSeason(int seasonNumber);
    Season* getSeason(int seasonNumber); // Returns nullptr if not found

    // Aggregate person data (all actors/directors across all episodes)
    std::vector<PersonPtr> getAllActors() const;
    std::vector<PersonPtr> getAllDirectors() const;

private:
    std::vector<Season> seasons;
};

#endif // SERIEH
