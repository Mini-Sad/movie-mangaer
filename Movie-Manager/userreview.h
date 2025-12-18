#ifndef USERREVIEW_H
#define USERREVIEW_H

#include <string>
#include <optional>

class UserReview
{
public:
    /**
     * Valued constructor
     * @param rating the user's rating (1-10), by default std::nullopt
     * @param comment the user's comment, by default the empty string
     */
    UserReview(std::optional<int> rating = std::nullopt, const std::string& comment = "");

    // Getters
    std::optional<int> getRating() const { return rating; }
    const std::string& getComment() const { return comment; }

    // Setters
    void setRating(int newRating);
    void removeRating();
    void setComment(const std::string& newComment);

private:
    std::optional<int> rating;  // 1-10 scale, nullopt = not rated
    std::string comment;
};

#endif // USERREVIEW_H
