#include "episode.h"
#include "mediainfo.h"
#include "userreview.h"
#include "person.h"

#include <string>

Episode::Episode(int number, std::string name, MediaInfo info, UserReview review, Person actors, Person directors, Person cameo)
    : number(number), name(name), info(info), review(review), actors(actors), directors(directors), cameo(cameo)
{

}
