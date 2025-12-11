#include "serie.h"

Serie::Serie(std::string name, std::string description, std::chrono::year_month_day releaseDate, ViewState state, std::optional<int> rating, std::string comment, Genre genres, Season seasons)
    : Media::Media(name, description, releaseDate, state, rating, comment, genres), seasons(seasons)
{

}
