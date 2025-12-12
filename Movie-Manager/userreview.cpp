#include "userreview.h"

#include <optional>
#include <string>

UserReview::UserReview()

{

}

UserReview::UserReview(ViewState state, std::optional<int> rating, std::string comment)
    : state(state), rating(rating), comment(comment)
{
}
