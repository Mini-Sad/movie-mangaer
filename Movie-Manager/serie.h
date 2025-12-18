#ifndef SERIE_H
#define SERIE_H

#include "media.h"
#include "season.h"

#include <vector>

class Serie : public Media
{
public:
    Serie(const std::string& name, std::chrono::year_month_day releaseDate);

    // Getters
    const std::vector<Season>& getSeasons() const { return seasons; }
    int getSeasonCount() const { return static_cast<int>(seasons.size()); }

    // Season management
    void addSeason(const Season& newSeason);
    void removeSeason(int seasonNumber); // Remove by number, not object

private:
    std::vector<Season> seasons;
};

#endif // SERIE_H
