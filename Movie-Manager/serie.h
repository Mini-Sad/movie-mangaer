#ifndef SERIE_H
#define SERIE_H

#include "media.h"
#include "season.h"

#include <string>
#include <chrono>
#include <optional>
#include <vector>

class Serie : public Media
{
public:
    Serie(std::string name, std::string description, std::chrono::year_month_day releaseDate, ViewState state, std::optional<int> rating, std::string comment, Genre genres, std::string tags);

private:
    std::vector<Season> seasons;
};

#endif // SERIE_H
