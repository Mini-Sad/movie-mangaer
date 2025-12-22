#include "season.h"
#include <algorithm>

Season::Season(int number, const std::string& name,
               std::chrono::year_month_day releaseDate)
    : number(number)
    , info(name, releaseDate)
    , review()
    , episodes()
{}

// ContentInfo forwarding
const std::string& Season::getName() const {
    return info.getName();
}

std::chrono::year_month_day Season::getReleaseDate() const {
    return info.getReleaseDate();
}

const std::string& Season::getDescription() const {
    return info.getDescription();
}

ViewState Season::getViewState() const {
    return info.getViewState();
}

void Season::setName(const std::string& newName) {
    info.setName(newName);
}

void Season::setDescription(const std::string& desc) {
    info.setDescription(desc);
}

void Season::setViewState(ViewState state) {
    info.setViewState(state);
}

// UserReview forwarding
std::optional<int> Season::getRating() const {
    return review.getRating();
}

const std::string& Season::getComment() const {
    return review.getComment();
}

void Season::setRating(int rating) {
    review.setRating(rating);
}

void Season::setComment(const std::string& comment) {
    review.setComment(comment);
}

// Episode management
void Season::addEpisode(const Episode& newEpisode) {
    episodes.push_back(newEpisode);
}

void Season::removeEpisode(int episodeNumber) {
    episodes.erase(
        std::remove_if(episodes.begin(), episodes.end(),
                       [episodeNumber](const Episode& e) {
                           return e.getNumber() == episodeNumber;
                       }),
        episodes.end()
        );
}

Episode* Season::getEpisode(int episodeNumber) {
    auto it = std::find_if(episodes.begin(), episodes.end(),
                           [episodeNumber](const Episode& e) {
                               return e.getNumber() == episodeNumber;
                           });

    return (it != episodes.end()) ? &(*it) : nullptr;
}

// Progress tracking
int Season::getWatchedCount() const {
    return std::count_if(episodes.begin(), episodes.end(),
                         [](const Episode& e) {
                             return e.getViewState() == ViewState::WATCHED;
                         });
}

float Season::getProgress() const {
    if (episodes.empty()) return 0.0f;
    return static_cast<float>(getWatchedCount()) / episodes.size();
}

bool Season::hasEpisode(int number) const {
    for (const auto& e : episodes) {
        if (e.getNumber() == number) return true;
    }
    return false;
}

int Season::getNextEpisodeNumber() const {
    if (episodes.empty()) return 1;

    int maxNum = 0;
    for (const auto& e : episodes) {
        if (e.getNumber() > maxNum) maxNum = e.getNumber();
    }
    return maxNum + 1;
}

void Season::setReleaseDate(std::chrono::year_month_day newDate)
{
    info.setReleaseDate(newDate);
}
