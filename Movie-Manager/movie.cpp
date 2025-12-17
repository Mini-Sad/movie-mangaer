#include "movie.h"
#include "media.h"
#include "person.h"

#include <string>
#include <chrono>
#include <optional>

Movie::Movie(std::string name, std::chrono::year_month_day releaseDate)
    : Media::Media(name, releaseDate), actors(), directors(), cameo()
{

}
