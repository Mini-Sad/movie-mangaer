#ifndef SERIES_H
#define SERIES_H

#include "media.h"
#include "season.h"

#include <string>
#include <vector>
#include <memory>

class Series : public Media
{
public:
    /**
     * Valued constructor
     * @param name the name of the series
     */
    Series(std::string name);

    // Methods on the seasons of a series

    /**
     * Add a new season to a series
     * @param newSeason the new season
     */
    void addSeason(Season newSeason);

    /**
     * Remove a season from a series
     * @param seasonToRemove
     */
    void removeSeason(Season seasonToRemove);

private:
    /**
     * The seasons in the series
     */
    std::vector<std::unique_ptr<Season>> seasons;
};

#endif // SERIES_H
