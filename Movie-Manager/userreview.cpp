#include "userreview.h"

UserReview::UserReview(std::optional<int> rating, const std::string& comment)
    : rating(rating), comment(comment)
{
}

void UserReview::setRating(int newRating) {
    // TODO: Add validation (1-10 range) in v2.0
    rating = newRating;
}

void UserReview::removeRating() {
    rating = std::nullopt;
}

void UserReview::setComment(const std::string& newComment) {
    comment = newComment;
}
