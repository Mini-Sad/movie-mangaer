#ifndef SEASON_H
#define SEASON_H

#include "mediainfo.h"
#include "episode.h"

#include <string>

class Season
{
public:
    Season(int number, std::string name, MediaInfo info, Episode episodes);

private:
    int number;
    std::string name;
    MediaInfo info;
    Episode episodes; // TODO liste d'épisode
};

#endif // SEASON_H
