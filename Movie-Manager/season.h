#ifndef SEASON_H
#define SEASON_H

#include "contentinfo.h"
#include "episode.h"

#include <string>
#include <vector>
#include <memory>

class Season
{
public:
    Season(int number, std::string name);

    void addEpisode(std::string name);
    void removeEpisode(std::string name);

private:
    int number;
    ContentInfo info;
    std::vector<std::unique_ptr<Episode>> episodes;
};

#endif // SEASON_H
