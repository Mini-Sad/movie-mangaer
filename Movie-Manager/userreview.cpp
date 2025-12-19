#include "userreview.h"

#include <string>
#include <optional> // for the rating

UserReview::UserReview(std::optional<int> rating, std::string comment)
    : rating(rating), comment(comment)
{
}

void UserReview::changeRating(int newRating)
{
    rating = newRating;
}

void UserReview::removeRating(void)
{
    rating.reset();
}

void UserReview::changeComment(std::string newComment)
{
    comment = newComment;
}
