#ifndef MEDIA_H
#define MEDIA_H

#include "contentinfo.h"
#include "userreview.h"

#include <string>
#include <chrono> // for the release date
#include <vector>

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
    /**
     * Valued constructor
     * @param name the name of the media
     * @param releaseDate the release date of the media
     */
    Media(std::string name, std::chrono::year_month_day releaseDate);

    // Methods on the media info

    /**
     * Change the name of the media
     * @param newName the new name
     */
    void setName(std::string newName);

    /**
     * Change the release date of the media
     * @param newDate the new release date
     */
    void setReleaseDate(std::chrono::year_month_day newDate);

    /**
     * Change the user's view state of the media
     * @param newViewState the new view state
     */
    void setViewState(ViewState newViewState);

    /**
     * Change the description of the media
     * @param newDescription the new description
     */
    void setDescription(std::string newDescription);

    // Methods on the user review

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

    // Methods on the genres of the media

    /**
     * Add a genre to the media
     * @param genre the genre to add the list
     */
    void addGenre(Genre newGenre);

    /**
     * Remove a genre to the media
     * @param genreToRemove the genre to remove from the list
     */
    void removeGenre(Genre genreToRemove);

protected:
    /**
     * The media's info
     */
    ContentInfo info;

    /**
     * The user's review on the media
     */
    UserReview review;

    /**
     * The genre of the media
     */
    std::vector<Genre> genres;
    std::vector<std::string> tags;
};

#endif // MEDIA_H
