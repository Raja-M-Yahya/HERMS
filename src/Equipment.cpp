#include "Equipment.h"
#include "HospitalException.h"
#include "Validator.h"
using namespace std;

Equipment::Equipment(int i, string name, int fee) : Resource(i)
{
    setEquipmentName(name);
    setUsageFee(fee);
}

string Equipment::getEquipmentName() const
{
    return equipmentName;
}

void Equipment::setEquipmentName(string name)
{
    Validator::checkText(name, 20, "Equipment name");
    equipmentName = name;
}

int Equipment::getUsageFee() const
{
    return usageFee;
}

void Equipment::setUsageFee(int fee)
{
    if (fee <= 0 || fee > 100000)
        throw HospitalException(HospitalException::INVALID_INPUT,
                                "Usage fee must be between 1 and 100000.");
    usageFee = fee;
}

string Equipment::getType() const
{
    return "Equipment";
}

string Equipment::getDetails() const
{
    return equipmentName;
}

int Equipment::getCharge() const
{
    return usageFee;
}

void Equipment::display(ostream& out) const
{
    Resource::display(out);
    out << " (" << equipmentName << ")";
}
