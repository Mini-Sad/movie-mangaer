#include "series.h"
#include "media.h"
#include "season.h"

#include <string>
#include <chrono>
#include <vector>

Series::Series(std::string name)
    : Media::Media(name), seasons()
{

}
