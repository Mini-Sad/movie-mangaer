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
    /**
     * Valued constructor
     * @param number the number of the episode
     * @param name the name of the episode
     */
    Episode(int number, std::string name);

    // Methods on the number of an episode

    /**
     * Change the number of an episode
     * @param newNumber the new number of the episode
     */
    void changeNumber(int newNumber);

    // Methods on an episode's info

    /**
     * Change the name of the episode
     * @param newName the new name
     */
    void changeName(std::string newName);

    /**
     * Change the release date of the episode
     * @param newDate the new release date
     */
    void changeReleaseDate(std::chrono::year_month_day newDate);

    /**
     * Change the user's view state of the episode
     * @param newViewState the new view state
     */
    void changeViewState(ViewState newViewState);

    /**
     * Change the description of the episode
     * @param newDescription the new description
     */
    void changeDescription(std::string newDescription);

    // Methods on the user's review of an episode

    /**
     * Change the user rating on a episode
     * @param newRating the new rating
     */
    void changeRating(int newRating);

    /**
     * Unset the user rating on a episode
     */
    void removeRating(void);

    /**
     * Change the user comment on a episode
     * @param newComment the new comment
     */
    void changeComment(std::string newComment);

    // Methods on the people linked to the episode

    /**
     * Add a cameo to the list of cameos
     * @param newCameo the new cameo to add
     */
    void addCameo(Person &newCameo);

    /**
     * Remove a cameo from the list of cameos
     * @param cameoToRemove the cameo to remove
     */
    void removeCameo(Person &cameoToRemove);

private:
    /**
     * The number of the episode in a season
     */
    int number;

    /**
     * The episode's info
     */
    ContentInfo info;

    /**
     * The user's review on the episode
     */
    UserReview review;

    /**
     * Cameo in the episode
     */
    std::vector<Person*> cameos;
};

#endif // EPISODE_H
