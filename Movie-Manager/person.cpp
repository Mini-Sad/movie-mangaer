#include "person.h"

Person::Person(const std::string& firstName, const std::string& lastName)
    : firstName(firstName), lastName(lastName)
{
}

std::string Person::getFullName() const {
    return firstName + " " + lastName;
}

void Person::setFirstName(const std::string& newName) {
    firstName = newName;
}

void Person::setLastName(const std::string& newName) {
    lastName = newName;
}

bool Person::operator==(const Person& other) const {
    return firstName == other.firstName && lastName == other.lastName;
}
