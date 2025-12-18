#ifndef EPISODE_H
#define EPISODE_H

#include "contentinfo.h"
#include "userreview.h"
#include "person.h"

#include <string>
#include <chrono>
#include <vector>

class Episode
{
public:
    Episode(int number, const std::string& name, std::chrono::year_month_day releaseDate);

    // Getters
    int getNumber() const { return number; }
    const std::string& getName() const { return info.getName(); }
    std::chrono::year_month_day getReleaseDate() const { return info.getReleaseDate(); }
    std::optional<int> getRating() const { return review.getRating(); }
    const std::string& getComment() const { return review.getComment(); }

    const std::vector<PersonPtr>& getActors() const { return actors; }
    const std::vector<PersonPtr>& getDirectors() const { return directors; }
    const std::vector<PersonPtr>& getCameos() const { return cameos; }

    // Setters
    void setRating(int rating) { review.setRating(rating); }
    void setComment(const std::string& comment) { review.setComment(comment); }

    // Person management
    void addActor(PersonPtr actor);
    void addDirector(PersonPtr director);
    void addCameo(PersonPtr cameo);

private:
    int number;
    ContentInfo info;
    UserReview review;
    std::vector<PersonPtr> actors;
    std::vector<PersonPtr> directors;
    std::vector<PersonPtr> cameos;
};

#endif // EPISODE_H
