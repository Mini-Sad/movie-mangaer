#ifndef MOVIE_H
#define MOVIE_H

#include "media.h"
#include "person.h"

#include <string>
#include <chrono>
#include <optional>
#include <vector>

class Movie : public Media
{
public:
    Movie(std::string name, std::string description, std::chrono::year_month_day releaseDate, ViewState state, std::optional<int> rating, std::string comment, Genre genres, std::string tags);

private:
    std::vector<Person> actors; // TODO liste de vecteur puisq'une personne peut se retrouver dans plusieurs média
    std::vector<Person> directors;
    std::vector<Person> cameo;
};

#endif // MOVIE_H
