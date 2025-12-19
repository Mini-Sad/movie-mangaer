#include "contentinfo.h"

#include <string>
#include <chrono> // for the release date

using std::chrono::year;
using std::chrono::month;
using std::chrono::day;

ContentInfo::ContentInfo(std::string name)
    : name(name), releaseDate(year(1900)/month(1)/day(1)), viewState(ViewState::NONE), description("Add a description")
{
}

void ContentInfo::changeName(std::string newName)
{
    name = newName;
}

void ContentInfo::changeReleaseDate(std::chrono::year_month_day newDate)
{
    releaseDate = newDate;
}

void ContentInfo::changeViewState(ViewState newViewState)
{
    viewState = newViewState;
}

void ContentInfo::changeDescription(std::string newDescription)
{
    description = newDescription;
}
