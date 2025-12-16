#ifndef SEASON_H
#define SEASON_H

#include "contentinfo.h"
#include "episode.h"

#include <string>
#include <vector>

class Season
{
public:
    Season(int number, std::string name, ContentInfo info);

private:
    int number;
    std::string name;
    ContentInfo info;
    std::vector<Episode> episodes;
};

#endif // SEASON_H
