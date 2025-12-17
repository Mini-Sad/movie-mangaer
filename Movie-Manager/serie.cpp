#include "serie.h"
#include "media.h"
#include "season.h"

#include <string>
#include <chrono>
#include <optional>
#include <vector>

Serie::Serie(std::string name, std::chrono::year_month_day releaseDate)
    : Media::Media(name, releaseDate), seasons()
{

}
