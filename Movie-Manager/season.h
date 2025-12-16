#ifndef SEASON_H
#define SEASON_H

#include "mediainfo.h"
#include "episode.h"

#include <string>
#include <vector>

class Season
{
public:
    Season(int number, std::string name, MediaInfo info);

private:
    int number;
    std::string name;
    MediaInfo info;
    std::vector<Episode> episodes;
};

#endif // SEASON_H
