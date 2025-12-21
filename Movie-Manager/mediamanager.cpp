#include "mediamanager.h"

MediaManager::MediaManager(QObject *parent)
    : QObject(parent)
{
    // Create sub-managers as children (auto-deleted with parent)
    movieManager = new MovieManager(this);
    serieManager = new SerieManager(this);

    // Forward signals from sub-managers
    connect(movieManager, &MovieManager::dataChanged,
            this, &MediaManager::mediaDataChanged);
    connect(serieManager, &SerieManager::dataChanged,
            this, &MediaManager::mediaDataChanged);
}

// Unified search

std::pair<std::vector<std::shared_ptr<Movie>>,
          std::vector<std::shared_ptr<Serie>>>
MediaManager::searchAll(const QString& query, MediaType type) const {
    std::vector<std::shared_ptr<Movie>> movies;
    std::vector<std::shared_ptr<Serie>> series;

    if (type == MOVIE || type == ALL) {
        movies = movieManager->searchByTitle(query);
    }

    if (type == SERIE || type == ALL) {
        series = serieManager->searchByTitle(query);
    }

    return {movies, series};
}

std::pair<std::vector<std::shared_ptr<Movie>>,
          std::vector<std::shared_ptr<Serie>>>
MediaManager::filterByGenre(Genre genre, MediaType type) const {
    std::vector<std::shared_ptr<Movie>> movies;
    std::vector<std::shared_ptr<Serie>> series;

    if (type == MOVIE || type == ALL) {
        movies = movieManager->filterByGenre(genre);
    }

    if (type == SERIE || type == ALL) {
        series = serieManager->filterByGenre(genre);
    }

    return {movies, series};
}

std::pair<std::vector<std::shared_ptr<Movie>>,
          std::vector<std::shared_ptr<Serie>>>
MediaManager::filterByViewState(ViewState state, MediaType type) const {
    std::vector<std::shared_ptr<Movie>> movies;
    std::vector<std::shared_ptr<Serie>> series;

    if (type == MOVIE || type == ALL) {
        movies = movieManager->filterByViewState(state);
    }

    if (type == SERIE || type == ALL) {
        series = serieManager->filterByViewState(state);
    }

    return {movies, series};
}

// Statistics

int MediaManager::getTotalMediaCount() const {
    return movieManager->getMovieCount() + serieManager->getSerieCount();
}

int MediaManager::getTotalWatchedCount() const {
    // Watched movies
    int watchedMovies = movieManager->filterByViewState(ViewState::WATCHED).size();

    // Fully completed series
    int completedSeries = serieManager->getCompleted().size();

    return watchedMovies + completedSeries;
}

float MediaManager::getAverageRating() const {
    int totalRated = 0;
    int sumRatings = 0;

    // Count rated movies
    for (const auto& movie : movieManager->getAllMovies()) {
        if (movie->getRating().has_value()) {
            sumRatings += movie->getRating().value();
            totalRated++;
        }
    }

    // Count rated series
    for (const auto& serie : serieManager->getAllSeries()) {
        if (serie->getRating().has_value()) {
            sumRatings += serie->getRating().value();
            totalRated++;
        }
    }

    if (totalRated == 0) return 0.0f;
    return static_cast<float>(sumRatings) / totalRated;
}

int MediaManager::getTotalEpisodes() const {
    return serieManager->getTotalEpisodeCount();
}

int MediaManager::getTotalWatchedEpisodes() const {
    return serieManager->getTotalWatchedEpisodes();
}

void MediaManager::clearAll() {
    movieManager->clear();
    serieManager->clear();
    emit mediaDataChanged();
}
