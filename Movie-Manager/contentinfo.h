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
     * @param name the name of the media, must be provided
     * @param releaseDate the release date of the media, must be provided
     * @param viewState the user's viewing state of the media, by default NONE
     * @param description a description of the media, by default the empty string
     */
    ContentInfo(std::string name, std::chrono::year_month_day releaseDate, ViewState viewState = ViewState::NONE, std::string description = "");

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
