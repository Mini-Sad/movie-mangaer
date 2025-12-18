#include "contentinfo.h"

ContentInfo::ContentInfo(const std::string& name,
                         std::chrono::year_month_day releaseDate,
                         ViewState viewState,
                         const std::string& description)
    : name(name), releaseDate(releaseDate), viewState(viewState), description(description)
{
}

void ContentInfo::setName(const std::string& newName) {
    name = newName;
}

void ContentInfo::setReleaseDate(std::chrono::year_month_day newDate) {
    releaseDate = newDate;
}

void ContentInfo::setViewState(ViewState newViewState) {
    viewState = newViewState;
}

void ContentInfo::setDescription(const std::string& newDescription) {
    description = newDescription;
}
