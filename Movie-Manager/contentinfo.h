#ifndef CONTENTINFO_H
#define CONTENTINFO_H

#include <string>
#include <chrono>

enum class ViewState {
    NONE,
    TO_WATCH,
    WATCHING,      // In progress
    WATCHED,
    TO_REWATCH,
    PAUSED,
    UPCOMING,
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
    ContentInfo(const std::string& name, 
                std::chrono::year_month_day releaseDate,
                ViewState viewState = ViewState::NONE,
                const std::string& description = "");

    // Getters
    const std::string& getName() const { return name; }
    std::chrono::year_month_day getReleaseDate() const { return releaseDate; }
    ViewState getViewState() const { return viewState; }
    const std::string& getDescription() const { return description; }

    // Setters
    void setName(const std::string& newName);
    void setReleaseDate(std::chrono::year_month_day newDate);
    void setViewState(ViewState newViewState);
    void setDescription(const std::string& newDescription);

private:
    std::string name;
    std::chrono::year_month_day releaseDate;
    ViewState viewState;
    std::string description;
};

#endif // CONTENTINFO_H
