#include "media.h"
#include "contentinfo.h"
#include "userreview.h"

#include <string>
#include <chrono>

Media::Media(std::string name, std::chrono::year_month_day releaseDate, Genre genres, std::string tags)
    : info(name, releaseDate), review(), genres(genres), tags(tags)
{

}
