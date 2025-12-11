#ifndef PERSON_H
#define PERSON_H

#include <string>

class Person
{
public:
    Person(std::string firstName, std::string lastName);

    void setFirstName(std::string newName);

    void setLastName(std::string newName);

private:
    std::string firstName;
    std::string lastName;
};

#endif // PERSON_H
