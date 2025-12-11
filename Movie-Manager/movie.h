#ifndef MOVIE_H
#define MOVIE_H

#include "media.h"
#include "person.h"

#include <string>
#include <chrono>
#include <optional>

class Movie : public Media
{
public:
    Movie(std::string name, std::string description, std::chrono::year_month_day releaseDate, ViewState state, std::optional<int> rating, std::string comment, Genre genres, Person actors, Person directors, Person cameo);

private:
    Person actors; // TODO liste de personne
    Person directors;
    Person cameo;
};

#endif // MOVIE_H
