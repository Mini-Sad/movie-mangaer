#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <memory>

class Person
{
public:
    Person(const std::string& firstName, const std::string& lastName);

    // Getters
    const std::string& getFirstName() const { return firstName; }
    const std::string& getLastName() const { return lastName; }
    std::string getFullName() const; // "FirstName LastName"

    // Setters
    void setFirstName(const std::string& newName);
    void setLastName(const std::string& newName);

    // Comparison operators (needed for std::find)
    bool operator==(const Person& other) const;
    bool operator!=(const Person& other) const { return !(*this == other); }

private:
    std::string firstName;
    std::string lastName;
};

// Type alias for shared person pointer (used throughout codebase)
using PersonPtr = std::shared_ptr<Person>;

#endif // PERSON_H
