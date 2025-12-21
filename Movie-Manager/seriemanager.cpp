#include "seriemanager.h"
#include <algorithm>
#include <QString>

SerieManager::SerieManager(QObject *parent)
    : QObject(parent)
    , series()
{}

// CRUD Operations

int SerieManager::addSerie(std::shared_ptr<Serie> serie) {
    if (!serie) return -1; // Reject null series

    series.push_back(serie);
    int index = static_cast<int>(series.size() - 1);

    emit serieAdded(index);       // Notify observers
    emit dataChanged();            // General refresh signal

    return index;
}

bool SerieManager::removeSerie(int index) {
    if (index < 0 || index >= static_cast<int>(series.size())) {
        return false; // Invalid index
    }

    series.erase(series.begin() + index);
    emit serieRemoved(index);
    emit dataChanged();

    return true;
}

std::shared_ptr<Serie> SerieManager::getSerie(int index) const {
    if (index < 0 || index >= static_cast<int>(series.size())) {
        return nullptr;
    }
    return series[index];
}

int SerieManager::getSerieCount() const {
    return static_cast<int>(series.size());
}

const std::vector<std::shared_ptr<Serie>>& SerieManager::getAllSeries() const {
    return series;
}

void SerieManager::clear() {
    series.clear();
    emit collectionCleared();
    emit dataChanged();
}

// Query Operations

std::vector<std::shared_ptr<Serie>> SerieManager::searchByTitle(const QString& query) const {
    std::vector<std::shared_ptr<Serie>> results;

    if (query.isEmpty()) {
        return series; // Empty query = return all
    }

    QString lowerQuery = query.toLower();

    for (const auto& serie : series) {
        QString serieTitle = QString::fromStdString(serie->getName()).toLower();
        if (serieTitle.contains(lowerQuery)) {
            results.push_back(serie);
        }
    }

    return results;
}

std::vector<std::shared_ptr<Serie>> SerieManager::filterByGenre(Genre genre) const {
    std::vector<std::shared_ptr<Serie>> results;

    for (const auto& serie : series) {
        if (serie->hasGenre(genre)) {
            results.push_back(serie);
        }
    }

    return results;
}

std::vector<std::shared_ptr<Serie>> SerieManager::filterByViewState(ViewState state) const {
    std::vector<std::shared_ptr<Serie>> results;

    for (const auto& serie : series) {
        if (serie->getViewState() == state) {
            results.push_back(serie);
        }
    }

    return results;
}

std::vector<std::shared_ptr<Serie>> SerieManager::getInProgress() const {
    std::vector<std::shared_ptr<Serie>> results;

    for (const auto& serie : series) {
        float progress = serie->getOverallProgress();
        if (progress > 0.0f && progress < 1.0f) {
            results.push_back(serie);
        }
    }

    return results;
}

std::vector<std::shared_ptr<Serie>> SerieManager::getCompleted() const {
    std::vector<std::shared_ptr<Serie>> results;

    for (const auto& serie : series) {
        if (serie->getOverallProgress() >= 1.0f) {
            results.push_back(serie);
        }
    }

    return results;
}

// Statistics

int SerieManager::getTotalEpisodeCount() const {
    int total = 0;
    for (const auto& serie : series) {
        total += serie->getTotalEpisodeCount();
    }
    return total;
}

int SerieManager::getTotalWatchedEpisodes() const {
    int total = 0;
    for (const auto& serie : series) {
        total += serie->getTotalWatchedEpisodes();
    }
    return total;
}

float SerieManager::getOverallProgress() const {
    int totalEpisodes = getTotalEpisodeCount();
    if (totalEpisodes == 0) return 0.0f;

    return static_cast<float>(getTotalWatchedEpisodes()) / totalEpisodes;
}
