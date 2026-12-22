#include "Person.h"
#include "HospitalException.h"
#include "Validator.h"
using namespace std;

Person::Person()
{
    id = 0;
    name = "";
}

Person::Person(int i, string n)
{
    if (i <= 0)
        throw HospitalException(HospitalException::INVALID_INPUT, "ID must be positive.");
    setName(n);
    id = i;
}

Person::~Person()
{
}

int Person::getId() const
{
    return id;
}

string Person::getName() const
{
    return name;
}

void Person::setName(string n)
{
    Validator::checkText(n, 24, "Name");
    name = n;
}
