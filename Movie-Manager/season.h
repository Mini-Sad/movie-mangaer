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
    Season(int number, std::string name, std::chrono::year_month_day releaseDate);

private:
    int number;
    ContentInfo info;
    std::vector<Episode> episodes;
};

#endif // SEASON_H
