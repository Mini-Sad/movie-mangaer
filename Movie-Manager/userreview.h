#ifndef USERREVIEW_H
#define USERREVIEW_H

#include <string>
#include <optional> // for the rating

enum ViewState {
    TO_WATCH,
    WATCHING, // (InProgress)
    WATCHED,
    TO_REWATCH,
    PAUSED,
    UPCOMMING,
};

class UserReview
{
public:
    /**
     * Default constructor
     */
    UserReview();

    /**
     * Constructor
     * @param state the viewing state for the viewer
     * @param rating the user's rating
     * @param comment the user's comment
     */
    UserReview(ViewState state, std::optional<int> rating, std::string comment);

    /**
     * Change the user view state
     * @param newState the new state
     */
    void setState(ViewState newState);

    /**
     * Change the user rating
     * @param newRating the new rating
     */
    void setRating(int newRating);

    /**
     * Reset the user rating
     */
    void removeRating(void);

    /**
     * Change the user comment
     * @param newComment the new comment
     */
    void setComment(std::string newComment);

private:
    ViewState state;
    std::optional<int> rating;
    std::string comment;
};

#endif // USERREVIEW_H
