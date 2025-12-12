#include "episode.h"
#include "mediainfo.h"
#include "userreview.h"
#include "person.h"

#include <string>

Episode::Episode(int number, std::string name, std::string description, std::chrono::year_month_day releaseDate)
    : number(number), info(name, description, releaseDate), review(), actors(), directors(), cameo()
{

}
