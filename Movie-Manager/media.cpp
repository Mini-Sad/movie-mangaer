#include "media.h"
#include "contentinfo.h"
#include "userreview.h"

#include <string>
#include <chrono>
#include <set>

Media::Media(std::string name)
    : info(name), review(), genres(), tags()
{

}
