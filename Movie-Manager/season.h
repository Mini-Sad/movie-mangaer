#ifndef SEASONH
#define SEASONH

#include "contentinfo.h"
#include "episode.h"
#include <string>
#include <chrono>
#include <vector>

class Season {
public:
    Season(int number, const std::string& name,
           std::chrono::year_month_day releaseDate);

    // Getters
    int getNumber() const { return number; }
    const std::string& getName() const;
    std::chrono::year_month_day getReleaseDate() const;
    const std::string& getDescription() const;
    ViewState getViewState() const;

    // UserReview forwarding
    std::optional<int> getRating() const;
    const std::string& getComment() const;

    // Episode access
    const std::vector<Episode>& getEpisodes() const { return episodes; }
    int getEpisodeCount() const { return static_cast<int>(episodes.size()); }

    // Calculate watched episodes
    int getWatchedCount() const;
    float getProgress() const; // Returns 0.0-1.0

    // Setters
    void setName(const std::string& newName);
    void setDescription(const std::string& desc);
    void setRating(int rating);
    void setComment(const std::string& comment);
    void setViewState(ViewState state);
    void setReleaseDate(std::chrono::year_month_day newDate);

    // Episode management
    void addEpisode(const Episode& newEpisode);
    void removeEpisode(int episodeNumber);
    Episode* getEpisode(int episodeNumber); // Returns nullptr if not found

    bool hasEpisode(int number) const;
    int getNextEpisodeNumber() const;

private:
    int number;
    ContentInfo info;
    UserReview review;
    std::vector<Episode> episodes;
};

#endif // SEASONH
