#include "jsonserializer.h"
#include <QFile>
#include <QJsonDocument>
#include <QDebug>
#include <chrono>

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
