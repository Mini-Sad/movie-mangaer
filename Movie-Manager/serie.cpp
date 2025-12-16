#include "serie.h"
#include "media.h"
#include "season.h"

#include <string>
#include <chrono>
#include <optional>
#include <vector>

Serie::Serie(std::string name, std::string description, std::chrono::year_month_day releaseDate, ViewState state, std::optional<int> rating, std::string comment, Genre genres, std::string tags)
    : Media::Media(name, description, releaseDate, state, rating, comment, genres, tags), seasons()
{

}
