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
    /**
     * Valued constructor
     * @param name the name of the serie
     */
    Serie(std::string name);

    // Methods on the seasons of a serie

    /**
     * Add a new season to a serie
     * @param newSeason the new season
     */
    void addSeason(Season newSeason);

    /**
     * Remove a season from a serie
     * @param seasonToRemove
     */
    void removeSeason(Season seasonToRemove);

private:
    /**
     * The seasons in the serie
     */
    std::vector<std::unique_ptr<Season>> seasons;
};

#endif // SERIE_H
