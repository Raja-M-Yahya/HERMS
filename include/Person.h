#ifndef PERSON_H
#define PERSON_H

#include <string>

class Person
{
protected:
    int id;
    std::string name;

public:
    Person();
    Person(int i, std::string n);
    virtual ~Person();

    int getId() const;
    std::string getName() const;
    void setName(std::string n);

    virtual std::string getRole() const = 0;
    virtual std::string getDetails() const = 0;
};

#endif
