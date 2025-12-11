#include "mediainfo.h"

MediaInfo::MediaInfo(std::string name, std::string description, std::chrono::year_month_day releaseDate)
    : name(name), description(description), releaseDate(releaseDate)
{
}
