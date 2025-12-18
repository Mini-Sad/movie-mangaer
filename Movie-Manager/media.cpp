#include "media.h"

Media::Media(const std::string& name, std::chrono::year_month_day releaseDate)
    : info(name, releaseDate), review(), genres(), tags()
{
}

// ContentInfo getters - delegation pattern
const std::string& Media::getName() const {
    return info.getName();
}

std::chrono::year_month_day Media::getReleaseDate() const {
    return info.getReleaseDate();
}

ViewState Media::getViewState() const {
    return info.getViewState();
}

const std::string& Media::getDescription() const {
    return info.getDescription();
}

// ContentInfo setters
void Media::setName(const std::string& newName) {
    info.setName(newName);
}

void Media::setReleaseDate(std::chrono::year_month_day newDate) {
    info.setReleaseDate(newDate);
}

void Media::setViewState(ViewState newViewState) {
    info.setViewState(newViewState);
}

void Media::setDescription(const std::string& newDescription) {
    info.setDescription(newDescription);
}

// UserReview getters
std::optional<int> Media::getRating() const {
    return review.getRating();
}

const std::string& Media::getComment() const {
    return review.getComment();
}

// UserReview setters
void Media::setRating(int newRating) {
    review.setRating(newRating);
}

void Media::removeRating() {
    review.removeRating();
}

void Media::setComment(const std::string& newComment) {
    review.setComment(newComment);
}

// Genre management
void Media::addGenre(Genre newGenre) {
    genres.insert(newGenre);
}

void Media::removeGenre(Genre genreToRemove) {
    genres.erase(genreToRemove);
}

bool Media::hasGenre(Genre genre) const {
    return genres.find(genre) != genres.end();
}

// Tag management
void Media::addTag(const std::string& newTag) {
    tags.insert(newTag);
}

void Media::removeTag(const std::string& tagToRemove) {
    tags.erase(tagToRemove);
}

bool Media::hasTag(const std::string& tag) const {
    return tags.find(tag) != tags.end();
}
