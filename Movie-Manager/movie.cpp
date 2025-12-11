#include "movie.h"
#include "media.h"
#include "person.h"

#include <string>
#include <chrono>
#include <optional>

Movie::Movie(std::string name, std::string description, std::chrono::year_month_day releaseDate, ViewState state, std::optional<int> rating, std::string comment, Genre genres, Person actors, Person directors, Person cameo)
    : Media::Media(name, description, releaseDate, state, rating, comment, genres), actors(actors), directors(directors), cameo(cameo)
{

}
