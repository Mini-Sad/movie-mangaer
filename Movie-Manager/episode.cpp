#include "episode.h"
#include "contentinfo.h"
#include "userreview.h"
#include "person.h"

#include <string>

Episode::Episode(int number, std::string name, ContentInfo info, UserReview review)
    : number(number), name(name), info(info), review(review), actors(), directors(), cameo()
{

}
