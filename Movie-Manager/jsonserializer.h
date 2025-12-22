#ifndef JSONSERIALIZER_H
#define JSONSERIALIZER_H

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <vector>
#include <memory>
#include "movie.h"
#include "person.h"
#include "serie.h"

/**
 * @brief Handles JSON serialization/deserialization for movies and persons
 */
class JsonSerializer
{
public:
    /**
     * @brief Save movies to JSON file
     * @param movies Vector of movies to save
     * @param filePath Path to JSON file
     * @return true if successful
     */
    static bool saveMovies(const std::vector<std::shared_ptr<Movie>>& movies,
                           const QString& filePath);

    /**
     * @brief Load movies from JSON file
     * @param filePath Path to JSON file
     * @return Vector of loaded movies (empty if failed)
     */
    static std::vector<std::shared_ptr<Movie>> loadMovies(const QString& filePath);

    // Serie serialization
    static bool saveSeries(const std::vector<std::shared_ptr<Serie>>& series,
                           const QString& filePath);
    static std::vector<std::shared_ptr<Serie>> loadSeries(const QString& filePath);


    // File-based save/load methods
    static void saveMoviesToFile(const std::vector<std::shared_ptr<Movie>>& movies, const QString& filePath);
    static void saveSeriesToFile(const std::vector<std::shared_ptr<Serie>>& series, const QString& filePath);
    static std::vector<std::shared_ptr<Movie>> loadMoviesFromFile(const QString& filePath);
    static std::vector<std::shared_ptr<Serie>> loadSeriesFromFile(const QString& filePath);

private:
    // Convert movie to JSON
    static QJsonObject movieToJson(const std::shared_ptr<Movie>& movie);

    // Convert JSON to movie
    static std::shared_ptr<Movie> jsonToMovie(const QJsonObject& json);

    // Convert person to JSON
    static QJsonObject personToJson(const PersonPtr& person);

    // Convert JSON to person
    static PersonPtr jsonToPerson(const QJsonObject& json);

    // Convert Genre enum to string
    static QString genreToString(Genre genre);

    // Convert string to Genre enum
    static Genre stringToGenre(const QString& str);

    // Convert ViewState enum to string
    static QString viewStateToString(ViewState state);

    // Convert string to ViewState enum
    static ViewState stringToViewState(const QString& str);

    /// serie helperzs
    static QJsonObject serieToJson(const std::shared_ptr<Serie>& serie);
    static std::shared_ptr<Serie> jsonToSerie(const QJsonObject& json);
    static QJsonObject seasonToJson(const Season& season);
    static Season jsonToSeason(const QJsonObject& json);
    static QJsonObject episodeToJson(const Episode& episode);
    static Episode jsonToEpisode(const QJsonObject& json);
};

#endif // JSONSERIALIZER_H
