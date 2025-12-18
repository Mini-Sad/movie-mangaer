#ifndef SERIE_H
#define SERIE_H

#include "media.h"
#include "season.h"

#include <string>
#include <vector>
#include <memory>

class Serie : public Media
{
public:
    Serie(std::string name);

    void addSeason(Season newSeason);
    void removeSeason(Season seasonToRemove);

private:
    std::vector<std::unique_ptr<Season>> seasons;
};

#endif // SERIE_H
