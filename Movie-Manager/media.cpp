#include "media.h"
#include "mediainfo.h"
#include "userreview.h"

#include <string>
#include <chrono>

Media::Media(std::string name, std::string description, std::chrono::year_month_day releaseDate, ViewState state, std::optional<int> rating, std::string comment, Genre genres, std::string tags)
    : info(name, description, releaseDate), review(state, rating, comment), genres(genres), tags(tags)
{

}
