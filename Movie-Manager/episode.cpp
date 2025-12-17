#include "episode.h"
#include "contentinfo.h"
#include "userreview.h"
#include "person.h"

#include <string>
#include <chrono>
#include <vector>

Episode::Episode(int number, std::string name, std::chrono::year_month_day releaseDate)
    : number(number), info(name, releaseDate), review(), actors(), directors(), cameo()
{

}
