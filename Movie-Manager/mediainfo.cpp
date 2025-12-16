#include "mediainfo.h"

#include <string>
#include <chrono> // for the release date

MediaInfo::MediaInfo(std::string name, std::chrono::year_month_day releaseDate, ViewState viewState, std::string description)
    : name(name), releaseDate(releaseDate), viewState(viewState), description(description)
{
}
