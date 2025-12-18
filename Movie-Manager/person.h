#ifndef PERSON_H
#define PERSON_H

#include <string>

class Person
{
public:
    /**
     * Valued constructor
     * @param firstName the person's first name
     * @param lastName the person's last name
     */
    Person(std::string firstName, std::string lastName);

    /**
     * Change a person's first name
     * @param newName the new first name
     */
    void changeFirstName(std::string newName);

    /**
     * Change a person's last name
     * @param newName the new last name
     */
    void changeLastName(std::string newName);

private:
    /**
     * The first name of the person
     */
    std::string firstName;

    /**
     * The last name of the person
     */
    std::string lastName;
};

#endif // PERSON_H
