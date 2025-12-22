#include "jsonserializer.h"
#include <QFile>
#include <QJsonDocument>
#include <QDebug>
#include <chrono>
#include <stdexcept>

bool JsonSerializer::saveMovies(const std::vector<std::shared_ptr<Movie>>& movies,
                                const QString& filePath)
{
    QJsonArray moviesArray;

    for (const auto& movie : movies) {
        moviesArray.append(movieToJson(movie));
    }

    QJsonObject root;
    root["version"] = "1.0";
    root["movies"] = moviesArray;

    QJsonDocument doc(root);

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Failed to open file for writing:" << filePath;
        return false;
    }

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    // qDebug() << "Saved" << movies.size() << "movies to" << filePath;
    return true;
}

std::vector<std::shared_ptr<Movie>> JsonSerializer::loadMovies(const QString& filePath)
{
    std::vector<std::shared_ptr<Movie>> movies;

    QFile file(filePath);
    if (!file.exists()) {
        // qDebug() << "No save file found at" << filePath;
        return movies;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Failed to open file for reading:" << filePath;
        return movies;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        qWarning() << "Failed to parse JSON from" << filePath;
        return movies;
    }

    QJsonObject root = doc.object();
    QJsonArray moviesArray = root["movies"].toArray();

    for (const QJsonValue& value : moviesArray) {
        auto movie = jsonToMovie(value.toObject());
        if (movie) {
            movies.push_back(movie);
        }
    }

    // qDebug() << "Loaded" << movies.size() << "movies from" << filePath;
    return movies;
}

QJsonObject JsonSerializer::movieToJson(const std::shared_ptr<Movie>& movie)
{
    QJsonObject obj;

    // Basic info
    obj["name"] = QString::fromStdString(movie->getName());

    auto date = movie->getReleaseDate();
    obj["releaseDate"] = QString("%1-%2-%3")
                             .arg(static_cast<int>(date.year()))
                             .arg(static_cast<unsigned>(date.month()), 2, 10, QChar('0'))
                             .arg(static_cast<unsigned>(date.day()), 2, 10, QChar('0'));

    obj["description"] = QString::fromStdString(movie->getDescription());

    // Rating
    if (movie->getRating().has_value()) {
        obj["rating"] = movie->getRating().value();
    }

    // View state
    obj["viewState"] = viewStateToString(movie->getViewState());

    // Comment
    obj["comment"] = QString::fromStdString(movie->getComment());

    // Genres
    QJsonArray genresArray;
    for (auto genre : movie->getGenres()) {
        genresArray.append(genreToString(genre));
    }
    obj["genres"] = genresArray;

    // Actors
    QJsonArray actorsArray;
    for (const auto& actor : movie->getActors()) {
        actorsArray.append(personToJson(actor));
    }
    obj["actors"] = actorsArray;

    // Directors
    QJsonArray directorsArray;
    for (const auto& director : movie->getDirectors()) {
        directorsArray.append(personToJson(director));
    }
    obj["directors"] = directorsArray;

    return obj;
}

std::shared_ptr<Movie> JsonSerializer::jsonToMovie(const QJsonObject& json)
{
    using namespace std::chrono;

    QString name = json["name"].toString();
    QString dateStr = json["releaseDate"].toString();

    // Parse date "YYYY-MM-DD"
    QStringList dateParts = dateStr.split("-");
    if (dateParts.size() != 3) {
        return nullptr;
    }

    int year = dateParts[0].toInt();
    int month = dateParts[1].toInt();
    int day = dateParts[2].toInt();

    year_month_day date = std::chrono::year{year} / std::chrono::month{static_cast<unsigned>(month)} /
                          std::chrono::day{static_cast<unsigned>(day)};

    auto movie = std::make_shared<Movie>(name.toStdString(), date);

    // Basic info
    movie->setDescription(json["description"].toString().toStdString());
    movie->setComment(json["comment"].toString().toStdString());

    // Rating
    if (json.contains("rating")) {
        movie->setRating(json["rating"].toInt());
    }

    // View state
    movie->setViewState(stringToViewState(json["viewState"].toString()));

    // Genres
    QJsonArray genresArray = json["genres"].toArray();
    for (const QJsonValue& value : genresArray) {
        movie->addGenre(stringToGenre(value.toString()));
    }

    // Actors
    QJsonArray actorsArray = json["actors"].toArray();
    for (const QJsonValue& value : actorsArray) {
        auto actor = jsonToPerson(value.toObject());
        if (actor) {
            movie->addActor(actor);
        }
    }

    // Directors
    QJsonArray directorsArray = json["directors"].toArray();
    for (const QJsonValue& value : directorsArray) {
        auto director = jsonToPerson(value.toObject());
        if (director) {
            movie->addDirector(director);
        }
    }

    return movie;
}

QJsonObject JsonSerializer::personToJson(const PersonPtr& person)
{
    QJsonObject obj;
    obj["firstName"] = QString::fromStdString(person->getFirstName());
    obj["lastName"] = QString::fromStdString(person->getLastName());
    return obj;
}

PersonPtr JsonSerializer::jsonToPerson(const QJsonObject& json)
{
    QString firstName = json["firstName"].toString();
    QString lastName = json["lastName"].toString();
    return std::make_shared<Person>(firstName.toStdString(), lastName.toStdString());
}

QString JsonSerializer::genreToString(Genre genre)
{
    switch (genre) {
    case Genre::ACTION: return "Action";
    case Genre::ADVENTURE: return "Adventure";
    case Genre::ANIMATION: return "Animation";
    case Genre::COMEDY: return "Comedy";
    case Genre::CRIME: return "Crime";
    case Genre::DOCUMENTARY: return "Documentary";
    case Genre::DRAMA: return "Drama";
    case Genre::FAMILY: return "Family";
    case Genre::FANTASY: return "Fantasy";
    case Genre::HISTORY: return "History";
    case Genre::HORROR: return "Horror";
    case Genre::MUSICAL: return "Musical";
    case Genre::MYSTERY: return "Mystery";
    case Genre::ROMANCE: return "Romance";
    case Genre::SCIFI: return "Sci-Fi";
    case Genre::TV_MOVIE: return "TV Movie";
    case Genre::THRILLER: return "Thriller";
    case Genre::WAR: return "War";
    case Genre::WESTERN: return "Western";
    default: return "Unknown";
    }
}

Genre JsonSerializer::stringToGenre(const QString& str)
{
    if (str == "Action") return Genre::ACTION;
    if (str == "Adventure") return Genre::ADVENTURE;
    if (str == "Animation") return Genre::ANIMATION;
    if (str == "Comedy") return Genre::COMEDY;
    if (str == "Crime") return Genre::CRIME;
    if (str == "Documentary") return Genre::DOCUMENTARY;
    if (str == "Drama") return Genre::DRAMA;
    if (str == "Family") return Genre::FAMILY;
    if (str == "Fantasy") return Genre::FANTASY;
    if (str == "History") return Genre::HISTORY;
    if (str == "Horror") return Genre::HORROR;
    if (str == "Musical") return Genre::MUSICAL;
    if (str == "Mystery") return Genre::MYSTERY;
    if (str == "Romance") return Genre::ROMANCE;
    if (str == "Sci-Fi") return Genre::SCIFI;
    if (str == "TV Movie") return Genre::TV_MOVIE;
    if (str == "Thriller") return Genre::THRILLER;
    if (str == "War") return Genre::WAR;
    if (str == "Western") return Genre::WESTERN;
    return Genre::DRAMA; // Default
}

QString JsonSerializer::viewStateToString(ViewState state)
{
    switch (state) {
    case ViewState::NONE: return "None";
    case ViewState::TO_WATCH: return "ToWatch";
    case ViewState::WATCHING: return "Watching";
    case ViewState::WATCHED: return "Watched";
    case ViewState::TO_REWATCH: return "ToRewatch";
    case ViewState::PAUSED: return "Paused";
    case ViewState::UPCOMING: return "Upcoming";
    default: return "None";
    }
}

ViewState JsonSerializer::stringToViewState(const QString& str)
{
    if (str == "ToWatch") return ViewState::TO_WATCH;
    if (str == "Watching") return ViewState::WATCHING;
    if (str == "Watched") return ViewState::WATCHED;
    if (str == "ToRewatch") return ViewState::TO_REWATCH;
    if (str == "Paused") return ViewState::PAUSED;
    if (str == "Upcoming") return ViewState::UPCOMING;
    return ViewState::NONE;
}


// === SERIE SERIALIZATION (ADD TO END OF FILE) ===

bool JsonSerializer::saveSeries(const std::vector<std::shared_ptr<Serie>>& series,
                                const QString& filePath) {
    QJsonArray seriesArray;

    for (const auto& serie : series) {
        seriesArray.append(serieToJson(serie));
    }

    QJsonDocument doc(seriesArray);
    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    return true;
}

std::vector<std::shared_ptr<Serie>> JsonSerializer::loadSeries(const QString& filePath) {
    std::vector<std::shared_ptr<Serie>> series;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return series;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonArray seriesArray = doc.array();

    for (const QJsonValue& value : seriesArray) {
        auto serie = jsonToSerie(value.toObject());
        if (serie) {
            series.push_back(serie);
        }
    }

    return series;
}

QJsonObject JsonSerializer::serieToJson(const std::shared_ptr<Serie>& serie) {
    QJsonObject obj;

    // Basic info
    obj["name"] = QString::fromStdString(serie->getName());
    auto date = serie->getReleaseDate();
    obj["releaseDate"] = QString("%1-%2-%3")
                             .arg(static_cast<int>(date.year()))
                             .arg(static_cast<unsigned>(date.month()), 2, 10, QChar('0'))
                             .arg(static_cast<unsigned>(date.day()), 2, 10, QChar('0'));
    obj["description"] = QString::fromStdString(serie->getDescription());

    // Rating
    if (serie->getRating().has_value()) {
        obj["rating"] = serie->getRating().value();
    }

    // View state and comment
    obj["viewState"] = viewStateToString(serie->getViewState());
    obj["comment"] = QString::fromStdString(serie->getComment());

    // Genres
    QJsonArray genresArray;
    for (auto genre : serie->getGenres()) {
        genresArray.append(genreToString(genre));
    }
    obj["genres"] = genresArray;

    // Seasons
    QJsonArray seasonsArray;
    for (const auto& season : serie->getSeasons()) {
        seasonsArray.append(seasonToJson(season));
    }
    obj["seasons"] = seasonsArray;

    return obj;
}

std::shared_ptr<Serie> JsonSerializer::jsonToSerie(const QJsonObject& json) {
    QString name = json["name"].toString();
    QString dateStr = json["releaseDate"].toString();

    // Parse date
    QStringList parts = dateStr.split('-');
    if (parts.size() != 3) return nullptr;

    auto date = std::chrono::year(parts[0].toInt()) /
                std::chrono::month(parts[1].toUInt()) /
                std::chrono::day(parts[2].toUInt());

    auto serie = std::make_shared<Serie>(name.toStdString(), date);

    // Description
    serie->setDescription(json["description"].toString().toStdString());

    // Rating
    if (json.contains("rating")) {
        serie->setRating(json["rating"].toInt());
    }

    // View state
    serie->setViewState(stringToViewState(json["viewState"].toString()));

    // Comment
    serie->setComment(json["comment"].toString().toStdString());

    // Genres
    QJsonArray genresArray = json["genres"].toArray();
    for (const QJsonValue& genreVal : genresArray) {
        serie->addGenre(stringToGenre(genreVal.toString()));
    }

    // Seasons
    QJsonArray seasonsArray = json["seasons"].toArray();
    for (const QJsonValue& seasonVal : seasonsArray) {
        Season season = jsonToSeason(seasonVal.toObject());
        serie->addSeason(season);
    }

    return serie;
}

QJsonObject JsonSerializer::seasonToJson(const Season& season) {
    QJsonObject obj;

    obj["number"] = season.getNumber();
    obj["name"] = QString::fromStdString(season.getName());

    auto date = season.getReleaseDate();
    obj["releaseDate"] = QString("%1-%2-%3")
                             .arg(static_cast<int>(date.year()))
                             .arg(static_cast<unsigned>(date.month()), 2, 10, QChar('0'))
                             .arg(static_cast<unsigned>(date.day()), 2, 10, QChar('0'));

    obj["description"] = QString::fromStdString(season.getDescription());

    if (season.getRating().has_value()) {
        obj["rating"] = season.getRating().value();
    }

    obj["comment"] = QString::fromStdString(season.getComment());

    // Episodes
    QJsonArray episodesArray;
    for (const auto& episode : season.getEpisodes()) {
        episodesArray.append(episodeToJson(episode));
    }
    obj["episodes"] = episodesArray;

    return obj;
}

Season JsonSerializer::jsonToSeason(const QJsonObject& json) {
    int number = json["number"].toInt();
    QString name = json["name"].toString();
    QString dateStr = json["releaseDate"].toString();

    QStringList parts = dateStr.split('-');
    auto date = std::chrono::year(parts[0].toInt()) /
                std::chrono::month(parts[1].toUInt()) /
                std::chrono::day(parts[2].toUInt());

    Season season(number, name.toStdString(), date);
    season.setDescription(json["description"].toString().toStdString());

    if (json.contains("rating")) {
        season.setRating(json["rating"].toInt());
    }

    season.setComment(json["comment"].toString().toStdString());

    // Episodes
    QJsonArray episodesArray = json["episodes"].toArray();
    for (const QJsonValue& epVal : episodesArray) {
        Episode episode = jsonToEpisode(epVal.toObject());
        season.addEpisode(episode);
    }

    return season;
}

QJsonObject JsonSerializer::episodeToJson(const Episode& episode) {
    QJsonObject obj;

    obj["number"] = episode.getNumber();
    obj["name"] = QString::fromStdString(episode.getName());

    auto date = episode.getReleaseDate();
    obj["releaseDate"] = QString("%1-%2-%3")
                             .arg(static_cast<int>(date.year()))
                             .arg(static_cast<unsigned>(date.month()), 2, 10, QChar('0'))
                             .arg(static_cast<unsigned>(date.day()), 2, 10, QChar('0'));

    obj["description"] = QString::fromStdString(episode.getDescription());
    obj["viewState"] = viewStateToString(episode.getViewState());

    if (episode.getRating().has_value()) {
        obj["rating"] = episode.getRating().value();
    }

    obj["comment"] = QString::fromStdString(episode.getComment());

    // Actors
    QJsonArray actorsArray;
    for (const auto& actor : episode.getActors()) {
        actorsArray.append(personToJson(actor));
    }
    obj["actors"] = actorsArray;

    // Directors
    QJsonArray directorsArray;
    for (const auto& director : episode.getDirectors()) {
        directorsArray.append(personToJson(director));
    }
    obj["directors"] = directorsArray;

    return obj;
}

Episode JsonSerializer::jsonToEpisode(const QJsonObject& json) {
    int number = json["number"].toInt();
    QString name = json["name"].toString();
    QString dateStr = json["releaseDate"].toString();

    QStringList parts = dateStr.split('-');
    auto date = std::chrono::year(parts[0].toInt()) /
                std::chrono::month(parts[1].toUInt()) /
                std::chrono::day(parts[2].toUInt());

    Episode episode(number, name.toStdString(), date);
    episode.setDescription(json["description"].toString().toStdString());
    episode.setViewState(stringToViewState(json["viewState"].toString()));

    if (json.contains("rating")) {
        episode.setRating(json["rating"].toInt());
    }

    episode.setComment(json["comment"].toString().toStdString());

    // Actors
    QJsonArray actorsArray = json["actors"].toArray();
    for (const QJsonValue& actorVal : actorsArray) {
        episode.addActor(jsonToPerson(actorVal.toObject()));
    }

    // Directors
    QJsonArray directorsArray = json["directors"].toArray();
    for (const QJsonValue& directorVal : directorsArray) {
        episode.addDirector(jsonToPerson(directorVal.toObject()));
    }

    return episode;
}


// ===== FILE OPERATIONS =====

void JsonSerializer::saveMoviesToFile(const std::vector<std::shared_ptr<Movie>>& movies, const QString& filePath)
{
    QJsonArray moviesArray;

    for (const auto& movie : movies) {
        moviesArray.append(movieToJson(movie));
    }

    QJsonDocument doc(moviesArray);
    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly)) {
        throw std::runtime_error("Failed to open file for writing: " + filePath.toStdString());
    }

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
}

void JsonSerializer::saveSeriesToFile(const std::vector<std::shared_ptr<Serie>>& series, const QString& filePath)
{
    QJsonArray seriesArray;

    for (const auto& serie : series) {
        seriesArray.append(serieToJson(serie));
    }

    QJsonDocument doc(seriesArray);
    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly)) {
        throw std::runtime_error("Failed to open file for writing: " + filePath.toStdString());
    }

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
}

std::vector<std::shared_ptr<Movie>> JsonSerializer::loadMoviesFromFile(const QString& filePath)
{
    std::vector<std::shared_ptr<Movie>> movies;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        throw std::runtime_error("Failed to open file for reading: " + filePath.toStdString());
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        throw std::runtime_error("Invalid JSON format: expected array");
    }

    QJsonArray moviesArray = doc.array();
    for (const QJsonValue& value : moviesArray) {
        if (value.isObject()) {
            auto movie = jsonToMovie(value.toObject());
            if (movie) {
                movies.push_back(movie);
            }
        }
    }

    return movies;
}

std::vector<std::shared_ptr<Serie>> JsonSerializer::loadSeriesFromFile(const QString& filePath)
{
    std::vector<std::shared_ptr<Serie>> series;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        throw std::runtime_error("Failed to open file for reading: " + filePath.toStdString());
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        throw std::runtime_error("Invalid JSON format: expected array");
    }

    QJsonArray seriesArray = doc.array();
    for (const QJsonValue& value : seriesArray) {
        if (value.isObject()) {
            auto serie = jsonToSerie(value.toObject());
            if (serie) {
                series.push_back(serie);
            }
        }
    }

    return series;
}
