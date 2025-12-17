#include "media.h"
#include "contentinfo.h"
#include "userreview.h"

#include <string>
#include <chrono>

Media::Media(std::string name, std::chrono::year_month_day releaseDate)
    : info(name, releaseDate), review(), genres(), tags()
{

}
