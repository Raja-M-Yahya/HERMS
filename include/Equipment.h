#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include "Resource.h"

class Equipment : public Resource
{
private:
    std::string equipmentName;
    int usageFee;

public:
    Equipment(int i, std::string name, int fee);

    std::string getEquipmentName() const;
    void setEquipmentName(std::string name);
    int getUsageFee() const;
    void setUsageFee(int fee);

    std::string getType() const;
    std::string getDetails() const;
    int getCharge() const;
    void display(std::ostream& out) const;
};

#endif
