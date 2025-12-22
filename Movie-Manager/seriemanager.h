#ifndef SERIEMANAGERH
#define SERIEMANAGERH

#include "serie.h"
#include "person.h"
#include <QObject>
#include <vector>
#include <memory>

/**
 * @brief Central manager for TV series collection
 *
 * Responsibilities:
 * - Store all series in the application
 * - Provide CRUD operations (Create, Read, Update, Delete)
 * - Emit signals when data changes for UI updates
 * - Filter/search capabilities
 * - Manage seasons and episodes through series
 */
class SerieManager : public QObject {
    Q_OBJECT

public:
    explicit SerieManager(QObject *parent = nullptr);

    // Serie CRUD Operations

    /**
     * @brief Add a new serie to the collection
     * @param serie Shared pointer to the serie
     * @return Index of added serie (-1 if nullptr)
     */
    int addSerie(std::shared_ptr<Serie> serie);

    /**
     * @brief Remove serie by index
     * @param index Position in the collection
     * @return true if removed, false if invalid index
     */
    bool removeSerie(int index);

    /**
     * @brief Get serie at specific index
     * @param index Position in the collection
     * @return Shared pointer to serie, or nullptr if invalid
     */
    std::shared_ptr<Serie> getSerie(int index) const;

    /**
     * @brief Get total number of series
     */
    int getSerieCount() const;

    /**
     * @brief Get all series for iteration
     */
    const std::vector<std::shared_ptr<Serie>>& getAllSeries() const;

    /**
     * @brief Remove all series from collection
     */
    void clear();

    // Query Operations

    /**
     * @brief Find series containing search term in title
     * @param query Search string (case-insensitive)
     * @return Vector of matching series
     */
    std::vector<std::shared_ptr<Serie>> searchByTitle(const QString& query) const;

    /**
     * @brief Filter series by genre
     * @param genre Genre to filter by
     * @return Vector of series with that genre
     */
    std::vector<std::shared_ptr<Serie>> filterByGenre(Genre genre) const;

    /**
     * @brief Filter series by view state
     * @param state View state to filter by
     * @return Vector of series with that state
     */
    std::vector<std::shared_ptr<Serie>> filterByViewState(ViewState state) const;

    /**
     * @brief Get series with unwatched episodes
     * @return Vector of series with progress < 100%
     */
    std::vector<std::shared_ptr<Serie>> getInProgress() const;

    /**
     * @brief Get series that are fully watched
     * @return Vector of series with progress == 100%
     */
    std::vector<std::shared_ptr<Serie>> getCompleted() const;

    // Statistics

    /**
     * @brief Calculate total episodes across all series
     */
    int getTotalEpisodeCount() const;

    /**
     * @brief Calculate total watched episodes across all series
     */
    int getTotalWatchedEpisodes() const;

    /**
     * @brief Calculate overall watch progress (0.0-1.0)
     */
    float getOverallProgress() const;

    const std::vector<std::shared_ptr<Serie>>& getSeries() const { return series; }

signals:
    /**
     * @brief Emitted when a serie is added
     * @param index Position where serie was added
     */
    void serieAdded(int index);

    /**
     * @brief Emitted when a serie is removed
     * @param index Position where serie was removed
     */
    void serieRemoved(int index);

    /**
     * @brief Emitted when any serie data changes (useful for triggering UI refresh)
     */
    void dataChanged();

    /**
     * @brief Emitted when collection is cleared
     */
    void collectionCleared();

    /**
     * @brief Emitted when episode watch status changes
     * @param serieIndex Index of serie containing the episode
     * @param seasonNumber Season number
     * @param episodeNumber Episode number
     */
    void episodeProgressChanged(int serieIndex, int seasonNumber, int episodeNumber);

private:
    std::vector<std::shared_ptr<Serie>> series;
};

#endif // SERIEMANAGERH
