#ifndef CONTENTINFO_H
#define CONTENTINFO_H

#include <string>
#include <chrono> // for the release date

enum class ViewState {
    NONE,
    TO_WATCH,
    WATCHING, // (InProgress)
    WATCHED,
    TO_REWATCH,
    PAUSED,
    UPCOMMING,
};

class ContentInfo
{
public:
    /**
     * Valued constructor
     * @param name the name of the media
     */
    ContentInfo(std::string name);

    // Methods on the name
    /**
     * Change the name of the media
     * @param newName the new name
     */
    void changeName(std::string newName);

    // Methods on the date
    /**
     * Change the release date of the media
     * @param newDate the new release date
     */
    void changeReleaseDate(std::chrono::year_month_day newDate);

    // Methods on the view state

    /**
     * Change the user's view state of the media
     * @param newViewState the new view state
     */
    void changeViewState(ViewState newViewState);

    // Methods on the description

    /**
     * Change the description of the media
     * @param newDescription the new description
     */
    void changeDescription(std::string newDescription);

private:
    /**
     * The name of the media
     */
    std::string name;

    /**
     * The release date of the media
     */
    std::chrono::year_month_day releaseDate;

    /**
     * The user's viewing state of the media
     */
    ViewState viewState;

    /**
     * A description of the media
     */
    std::string description;
};

#endif // CONTENTINFO_H
