#include "moviemanager.h"
#include <algorithm>
#include <QString>

MovieManager::MovieManager(QObject *parent)
    : QObject(parent), movies()
{
}

int MovieManager::addMovie(std::shared_ptr<Movie> movie)
{
    if (!movie) {
        return -1; // Reject null movies
    }
    
    movies.push_back(movie);
    int index = static_cast<int>(movies.size()) - 1;
    
    emit movieAdded(index);      // Notify observers
    emit dataChanged();           // General refresh signal
    
    return index;
}

bool MovieManager::removeMovie(int index)
{
    if (index < 0 || index >= static_cast<int>(movies.size())) {
        return false; // Invalid index
    }
    
    movies.erase(movies.begin() + index);
    
    emit movieRemoved(index);
    emit dataChanged();
    
    return true;
}

std::shared_ptr<Movie> MovieManager::getMovie(int index) const
{
    if (index < 0 || index >= static_cast<int>(movies.size())) {
        return nullptr;
    }
    return movies[index];
}

int MovieManager::getMovieCount() const
{
    return static_cast<int>(movies.size());
}

const std::vector<std::shared_ptr<Movie>>& MovieManager::getAllMovies() const
{
    return movies;
}

void MovieManager::clear()
{
    movies.clear();
    emit collectionCleared();
    emit dataChanged();
}

// ===== Query Operations =====

std::vector<std::shared_ptr<Movie>> MovieManager::searchByTitle(const QString& query) const
{
    std::vector<std::shared_ptr<Movie>> results;
    
    if (query.isEmpty()) {
        return movies; // Empty query = return all
    }
    
    QString lowerQuery = query.toLower();
    
    for (const auto& movie : movies) {
        QString movieTitle = QString::fromStdString(movie->getName()).toLower();
        if (movieTitle.contains(lowerQuery)) {
            results.push_back(movie);
        }
    }
    
    return results;
}

std::vector<std::shared_ptr<Movie>> MovieManager::filterByGenre(Genre genre) const
{
    std::vector<std::shared_ptr<Movie>> results;
    
    for (const auto& movie : movies) {
        if (movie->hasGenre(genre)) {
            results.push_back(movie);
        }
    }
    
    return results;
}

std::vector<std::shared_ptr<Movie>> MovieManager::filterByViewState(ViewState state) const
{
    std::vector<std::shared_ptr<Movie>> results;
    
    for (const auto& movie : movies) {
        if (movie->getViewState() == state) {
            results.push_back(movie);
        }
    }
    
    return results;
}
