#ifndef USERREVIEW_H
#define USERREVIEW_H

#include <string>
#include <optional> // for the rating

class UserReview
{
public:
    /**
     * Valued constructor
     * @param rating the user's rating, by default std::nullopt
     * @param comment the user's comment, by default the empty string
     */
    UserReview(std::optional<int> rating = std::nullopt, std::string comment = "");

    // Methods on the user's rating

    /**
     * Change the user rating
     * @param newRating the new rating
     */
    void changeRating(int newRating);

    /**
     * Reset the user rating
     */
    void removeRating(void);

    // Methods on the user's comment

    /**
     * Change the user comment
     * @param newComment the new comment
     */
    void changeComment(std::string newComment);

private:
    /**
     * The user's rating on a Media
     */
    std::optional<int> rating;

    /**
     * The user's comment on a Media
     */
    std::string comment;
};

#endif // USERREVIEW_H
