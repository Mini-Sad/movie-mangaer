#include "season.h"
#include "contentinfo.h"
#include "episode.h"

#include <string>
#include <chrono>
#include <vector>

Season::Season(int number, std::string name)
    : number(number), info(name), actors(), directors(), episodes()
{

}
