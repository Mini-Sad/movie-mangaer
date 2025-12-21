#ifndef MEDIAMANAGERH
#define MEDIAMANAGERH

#include "moviemanager.h"
#include "seriemanager.h"
#include <QObject>
#include <memory>

/**
 * @brief Unified manager for both movies and series
 *
 * Responsibilities:
 * - Coordinate MovieManager and SerieManager
 * - Provide unified search across both media types
 * - Aggregate statistics
 * - Single interface for UI layer
 */
class MediaManager : public QObject {
    Q_OBJECT

public:
    enum MediaType {
        MOVIE,
        SERIE,
        ALL
    };

    explicit MediaManager(QObject *parent = nullptr);

    // Access to sub-managers
    MovieManager* getMovieManager() { return movieManager; }
    SerieManager* getSerieManager() { return serieManager; }

    const MovieManager* getMovieManager() const { return movieManager; }
    const SerieManager* getSerieManager() const { return serieManager; }

    // Unified operations

    /**
     * @brief Search across both movies and series
     * @param query Search term
     * @param type Which media type to search (default: ALL)
     * @return Pair of <movies, series> matching the query
     */
    std::pair<std::vector<std::shared_ptr<Movie>>,
              std::vector<std::shared_ptr<Serie>>>
    searchAll(const QString& query, MediaType type = ALL) const;

    /**
     * @brief Filter by genre across both media types
     */
    std::pair<std::vector<std::shared_ptr<Movie>>,
              std::vector<std::shared_ptr<Serie>>>
    filterByGenre(Genre genre, MediaType type = ALL) const;

    /**
     * @brief Filter by view state across both media types
     */
    std::pair<std::vector<std::shared_ptr<Movie>>,
              std::vector<std::shared_ptr<Serie>>>
    filterByViewState(ViewState state, MediaType type = ALL) const;

    // Aggregate statistics

    /**
     * @brief Total number of media items (movies + series)
     */
    int getTotalMediaCount() const;

    /**
     * @brief Total watched movies + fully watched series
     */
    int getTotalWatchedCount() const;

    /**
     * @brief Average rating across all rated media
     */
    float getAverageRating() const;

    /**
     * @brief Total episodes across all series
     */
    int getTotalEpisodes() const;

    /**
     * @brief Total watched episodes
     */
    int getTotalWatchedEpisodes() const;

    /**
     * @brief Clear all data (both movies and series)
     */
    void clearAll();

signals:
    /**
     * @brief Emitted when any media data changes
     */
    void mediaDataChanged();

private:
    MovieManager* movieManager;
    SerieManager* serieManager;
};

#endif // MEDIAMANAGERH
