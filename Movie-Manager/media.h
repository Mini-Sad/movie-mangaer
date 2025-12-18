#ifndef MEDIA_H
#define MEDIA_H

#include "contentinfo.h"
#include "userreview.h"

#include <string>
#include <chrono>
#include <set>

enum class Genre {
    ACTION,
    ADVENTURE,
    ANIMATION,
    COMEDY,
    CRIME,
    DOCUMENTARY,
    DRAMA,
    FAMILY,
    FANTASY,
    HISTORY,
    HORROR,
    MUSICAL,
    MYSTERY,
    ROMANCE,
    SCIFI,
    TV_MOVIE,
    THRILLER,
    WAR,
    WESTERN,
};

class Media
{
public:
    Media(const std::string& name, std::chrono::year_month_day releaseDate);
    virtual ~Media() = default; // Virtual destructor for polymorphism

    // Getters - ContentInfo forwarding
    const std::string& getName() const;
    std::chrono::year_month_day getReleaseDate() const;
    ViewState getViewState() const;
    const std::string& getDescription() const;

    // Getters - UserReview forwarding
    std::optional<int> getRating() const;
    const std::string& getComment() const;

    // Getters - Direct access
    const std::set<Genre>& getGenres() const { return genres; }
    const std::set<std::string>& getTags() const { return tags; }

    // Setters - ContentInfo
    void setName(const std::string& newName);
    void setReleaseDate(std::chrono::year_month_day newDate);
    void setViewState(ViewState newViewState);
    void setDescription(const std::string& newDescription);

    // Setters - UserReview
    void setRating(int newRating);
    void removeRating();
    void setComment(const std::string& newComment);

    // Genre management
    void addGenre(Genre newGenre);
    void removeGenre(Genre genreToRemove);
    bool hasGenre(Genre genre) const;

    // Tag management
    void addTag(const std::string& newTag);
    void removeTag(const std::string& tagToRemove);
    bool hasTag(const std::string& tag) const;

protected:
    ContentInfo info;
    UserReview review;
    std::set<Genre> genres;
    std::set<std::string> tags;
};

#endif // MEDIA_H
