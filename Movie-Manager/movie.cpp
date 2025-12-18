#include "movie.h"
#include "media.h"
#include "person.h"

#include <string>
#include <chrono>
#include <vector>

Movie::Movie(std::string name)
    : Media::Media(name), actors(), directors(), cameos()
{

}
