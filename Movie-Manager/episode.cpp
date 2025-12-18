#include "episode.h"
#include "contentinfo.h"
#include "userreview.h"
#include "person.h"

#include <string>
#include <chrono>
#include <vector>

Episode::Episode(int number, std::string name)
    : number(number), info(name), review(), actors(), directors(), cameo()
{

}
