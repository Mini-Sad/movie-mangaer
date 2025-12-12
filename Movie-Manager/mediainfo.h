#ifndef MEDIAINFO_H
#define MEDIAINFO_H

#include <string>
#include <chrono> // for the release date

class MediaInfo
{
public:
    /**
     * Default constructor
     */
    MediaInfo();

    /**
     * Constructor
     * @param name the name of the media
     * @param description a description of the media
     * @param releaseDate the release date of the media
     */
    MediaInfo(std::string name, std::string description, std::chrono::year_month_day releaseDate);

    /**
     * Change the name of the media
     * @param newName the new name
     */
    void setName(std::string newName);

    /**
     * Change the description of the media
     * @param newDescription the new description
     */
    void setDescription(std::string newDescription);

    /**
     * Change the release date of the media
     * @param newDate the new release date
     */
    void setReleaseDate(std::chrono::year_month_day newDate);

private:
    std::string name;
    std::string description;
    std::chrono::year_month_day releaseDate;
};

#endif // MEDIAINFO_H
