#include "serie.h"
#include "media.h"
#include "season.h"

#include <string>
#include <chrono>
#include <vector>

Serie::Serie(std::string name)
    : Media::Media(name), seasons()
{

}
