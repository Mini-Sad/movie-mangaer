#ifndef EPISODEH
#define EPISODEH

#include "contentinfo.h"
#include "userreview.h"
#include "person.h"
#include <string>
#include <chrono>
#include <vector>
#include <memory>

// Use the same PersonPtr alias as Movie
using PersonPtr = std::shared_ptr<Person>;

class Episode {
public:
    Episode(int number, const std::string& name,
            std::chrono::year_month_day releaseDate);

    // Getters
    int getNumber() const { return number; }
    const std::string& getName() const;
    std::chrono::year_month_day getReleaseDate() const;
    const std::string& getDescription() const;
    ViewState getViewState() const;

    std::optional<int> getRating() const;
    const std::string& getComment() const;

    const std::vector<PersonPtr>& getActors() const { return actors; }
    const std::vector<PersonPtr>& getDirectors() const { return directors; }

    // Setters
    void setName(const std::string& newName);
    void setDescription(const std::string& desc);
    void setViewState(ViewState state);
    void setRating(int rating);
    void removeRating();
    void setComment(const std::string& comment);
    void setReleaseDate(std::chrono::year_month_day newDate);

    // Person management
    void addActor(PersonPtr actor);
    void addDirector(PersonPtr director);
    void removeActor(PersonPtr actor);
    void removeDirector(PersonPtr director);

private:
    int number;
    ContentInfo info;
    UserReview review;
    std::vector<PersonPtr> actors;
    std::vector<PersonPtr> directors;
};

#endif // EPISODEH
