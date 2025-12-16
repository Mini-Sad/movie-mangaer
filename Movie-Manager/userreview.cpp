#include "userreview.h"

#include <string>
#include <optional> // for the rating

UserReview::UserReview(std::optional<int> rating, std::string comment)
    : rating(rating), comment(comment)
{
}
