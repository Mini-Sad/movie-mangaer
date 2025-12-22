#ifndef MOVIEMANAGER_H
#define MOVIEMANAGER_H

#include "movie.h"
#include "person.h"
#include <QObject>
#include <vector>
#include <memory>

/**
 * @brief Central manager for movie collection
 *
 * Responsibilities:
 * - Store all movies in the application
 * - Provide CRUD operations (Create, Read, Update, Delete)
 * - Emit signals when data changes (for UI updates)
 * - Filter/search capabilities
 */
class MovieManager : public QObject
{
    Q_OBJECT  // Required for signals/slots

public:
    explicit MovieManager(QObject *parent = nullptr);

    // ===== Movie CRUD Operations =====

    /**
     * @brief Add a new movie to the collection
     * @param movie Shared pointer to the movie
     * @return Index of added movie (-1 if nullptr)
     */
    int addMovie(std::shared_ptr<Movie> movie);

    /**
     * @brief Remove movie by index
     * @param index Position in the collection
     * @return true if removed, false if invalid index
     */
    bool removeMovie(int index);

    /**
     * @brief Get movie at specific index
     * @param index Position in the collection
     * @return Shared pointer to movie, or nullptr if invalid
     */
    std::shared_ptr<Movie> getMovie(int index) const;

    /**
     * @brief Get total number of movies
     */
    int getMovieCount() const;

    /**
     * @brief Get all movies (for iteration)
     */
    const std::vector<std::shared_ptr<Movie>>& getAllMovies() const;

    /**
     * @brief Remove all movies from collection
     */
    void clear();

    // ===== Query Operations =====

    /**
     * @brief Find movies containing search term in title
     * @param query Search string (case-insensitive)
     * @return Vector of matching movies
     */
    std::vector<std::shared_ptr<Movie>> searchByTitle(const QString& query) const;

    /**
     * @brief Filter movies by genre
     * @param genre Genre to filter by
     * @return Vector of movies with that genre
     */
    std::vector<std::shared_ptr<Movie>> filterByGenre(Genre genre) const;

    /**
     * @brief Filter movies by view state
     * @param state View state to filter by
     * @return Vector of movies with that state
     */
    std::vector<std::shared_ptr<Movie>> filterByViewState(ViewState state) const;

    const std::vector<std::shared_ptr<Movie>>& getMovies() const { return movies; }

signals:
    /**
     * @brief Emitted when a movie is added
     * @param index Position where movie was added
     */
    void movieAdded(int index);

    /**
     * @brief Emitted when a movie is removed
     * @param index Position where movie was removed
     */
    void movieRemoved(int index);

    /**
     * @brief Emitted when any movie data changes
     * (useful for triggering UI refresh)
     */
    void dataChanged();

    /**
     * @brief Emitted when collection is cleared
     */
    void collectionCleared();

private:
    std::vector<std::shared_ptr<Movie>> movies;
};

#endif // MOVIEMANAGER_H
