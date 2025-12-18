#include "contentinfo.h"

#include <string>
#include <chrono> // for the release date

using year  = std::chrono::year;
using month = std::chrono::month;
using day   = std::chrono::day;

ContentInfo::ContentInfo(std::string name)
    : name(name), releaseDate(year(1900)/month(1)/day(1)), viewState(ViewState::NONE), description("Add a description")
{

}
