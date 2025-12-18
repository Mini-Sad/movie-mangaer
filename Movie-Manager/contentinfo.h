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

    /**
     * Change the name of the media
     * @param newName the new name
     */
    void changeName(std::string newName);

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
