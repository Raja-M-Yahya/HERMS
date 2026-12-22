#include <cctype>
#include "Bed.h"
#include "Validator.h"
using namespace std;

Bed::Bed(int i, string w) : Resource(i)
{
    setWard(w);
}

string Bed::getWard() const
{
    return ward;
}

void Bed::setWard(string w)
{
    Validator::checkText(w, 20, "Ward");
    ward = w;
}

bool Bed::isICU() const
{
    string upper = Validator::trim(ward);
    for (int i = 0; i < (int)upper.length(); i++)
        upper[i] = toupper(upper[i]);
    return upper == "ICU";
}

string Bed::getType() const
{
    return "Bed";
}

string Bed::getDetails() const
{
    return ward;
}

int Bed::getCharge() const
{
    if (isICU())
        return ICU_CHARGE;
    return GENERAL_CHARGE;
}

void Bed::display(ostream& out) const
{
    Resource::display(out);
    out << " (" << ward << ")";
}
