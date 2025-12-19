#ifndef SEASON_H
#define SEASON_H

#include "contentinfo.h"
#include "episode.h"

#include <string>
#include <chrono>
#include <vector>
#include <memory>

class Season
{
public:
    /**
     * Valued constructor
     * @param number
     * @param name
     */
    Season(int number, std::string name);

    // Methods on the number of a season

    /**
     * Change the number of an season
     * @param newNumber the new number of the season
     */
    void changeNumber(int newNumber);

    // Methods on a season's info

    /**
     * Change the name of the season
     * @param newName the new name
     */
    void changeName(std::string newName);

    /**
     * Change the release date of the season
     * @param newDate the new release date
     */
    void changeReleaseDate(std::chrono::year_month_day newDate);

    /**
     * Change the user's view state of the season
     * @param newViewState the new view state
     */
    void changeViewState(ViewState newViewState);

    /**
     * Change the description of the season
     * @param newDescription the new description
     */
    void changeDescription(std::string newDescription);

    // Methods on the people linked to a season

    /**
     * Add an actor to the list of actors
     * @param newActor the new actor to add
     */
    void addActor(Person &newActor);

    /**
     * Remove an actor from the list of actors
     * @param actorToRemove the actor to remove
     */
    void removeActor(Person &actorToRemove);

    /**
     * Add a director to the list of directors
     * @param newDirector the new director to add
     */
    void addDirector(Person &newDirector);

    /**
     * Remove an director from the list of directors
     * @param directorToRemove the director to remove
     */
    void removeDirector(Person &directorToRemove);

    // Methods on the episodes of a season

    /**
     * Add an episode to the season
     * @param name the name of the episode
     */
    void addEpisode(std::string name);

    /**
     * Remove an episode from the season
     * @param name the name of the episode to remove
     */
    void removeEpisode(std::string name);

private:
    /**
     * The nomber of the season
     */
    int number;

    /**
     * The season's info
     */
    ContentInfo info;

    /**
     * Actors of the episode
     */
    std::vector<Person*> actors;

    /**
     * Directors of the episode
     */
    std::vector<Person*> directors;

    /**
     * The episodes in the season
     */
    std::vector<std::unique_ptr<Episode>> episodes;
};

#endif // SEASON_H
