#ifndef MEDIA_H
#define MEDIA_H

#include "contentinfo.h"
#include "userreview.h"

#include <string>
#include <chrono> // for the release date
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
    /**
     * Valued constructor
     * @param name the name of the media
     * @param releaseDate the release date of the media
     */
    Media(std::string name, std::chrono::year_month_day releaseDate);

    // Methods on a media's info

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

    // Methods on the user's review of a media

    /**
     * Change the user rating on a media
     * @param newRating the new rating
     */
    void setRating(int newRating);

    /**
     * Unset the user rating on a media
     */
    void removeRating(void);

    /**
     * Change the user comment on a media
     * @param newComment the new comment
     */
    void setComment(std::string newComment);

    // Methods on the genres of a media

    /**
     * Add a genre to a media
     * @param genre the genre to add
     */
    void addGenre(Genre newGenre);

    /**
     * Remove a genre from a media
     * @param genreToRemove the genre to remove
     */
    void removeGenre(Genre genreToRemove);

    // Methods on the tags of a media

    /**
     * Add a tag to a media
     * @param newTag the tag to add
     */
    void addTag(std::string newTag);

    /**
     * Remove a tag from a media
     * @param tagToRemove the tag to remove
     */
    void removeTag(std::string tagToRemove);
protected:
    /**
     * The media's info
     */
    ContentInfo info;

    /**
     * The user's review on a media
     */
    UserReview review;

    /**
     * The different genres of a media
     */
    std::set<Genre> genres;

    /**
     * The user's tags on a media
     */
    std::set<std::string> tags;
};

#endif // MEDIA_H
