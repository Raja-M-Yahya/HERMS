#include "BillItem.h"
#include "HospitalException.h"
#include "Validator.h"
using namespace std;

BillItem::BillItem()
{
    description = "";
    amount = 0;
}

BillItem::BillItem(string d, int a)
{
    Validator::checkText(d, 60, "Bill description");
    if (a <= 0 || a > 1000000)
        throw HospitalException(HospitalException::INVALID_INPUT,
                                "Charge must be between 1 and 1000000.");
    description = d;
    amount = a;
}

string BillItem::getDescription() const
{
    return description;
}

int BillItem::getAmount() const
{
    return amount;
}

ostream& operator<<(ostream& out, const BillItem& item)
{
    out << item.description << " : Rs " << item.amount;
    return out;
}
