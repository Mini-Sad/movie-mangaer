#include "episode.h"
#include <algorithm>

Episode::Episode(int number, const std::string& name,
                 std::chrono::year_month_day releaseDate)
    : number(number)
    , info(name, releaseDate)
    , review()
    , actors()
    , directors()
{}

// ContentInfo forwarding
const std::string& Episode::getName() const {
    return info.getName();
}

std::chrono::year_month_day Episode::getReleaseDate() const {
    return info.getReleaseDate();
}

const std::string& Episode::getDescription() const {
    return info.getDescription();
}

ViewState Episode::getViewState() const {
    return info.getViewState();
}

void Episode::setName(const std::string& newName) {
    info.setName(newName);
}

void Episode::setDescription(const std::string& desc) {
    info.setDescription(desc);
}

void Episode::setViewState(ViewState state) {
    info.setViewState(state);
}

// UserReview forwarding
std::optional<int> Episode::getRating() const {
    return review.getRating();
}

const std::string& Episode::getComment() const {
    return review.getComment();
}

void Episode::setRating(int rating) {
    review.setRating(rating);
}

void Episode::removeRating() {
    review.removeRating();
}

void Episode::setComment(const std::string& comment) {
    review.setComment(comment);
}

// Person management
void Episode::addActor(PersonPtr actor) {
    if (actor) {
        actors.push_back(actor);
    }
}

void Episode::addDirector(PersonPtr director) {
    if (director) {
        directors.push_back(director);
    }
}

void Episode::removeActor(PersonPtr actor) {
    actors.erase(
        std::remove(actors.begin(), actors.end(), actor),
        actors.end()
        );
}

void Episode::removeDirector(PersonPtr director) {
    directors.erase(
        std::remove(directors.begin(), directors.end(), director),
        directors.end()
        );
}

void Episode::setReleaseDate(std::chrono::year_month_day newDate)
{
    info.setReleaseDate(newDate);
}
