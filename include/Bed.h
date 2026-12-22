#ifndef BED_H
#define BED_H

#include "Resource.h"

class Bed : public Resource
{
private:
    std::string ward;

public:
    enum { GENERAL_CHARGE = 3000, ICU_CHARGE = 8000 };

    Bed(int i, std::string w);

    std::string getWard() const;
    void setWard(std::string w);
    bool isICU() const;

    std::string getType() const;
    std::string getDetails() const;
    int getCharge() const;
    void display(std::ostream& out) const;
};

#endif
