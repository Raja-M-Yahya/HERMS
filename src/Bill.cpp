#include "Bill.h"
#include "HospitalException.h"
using namespace std;

Bill::Bill()
{
    itemTotal = 0;
    paid = false;
}

int Bill::getItemCount() const
{
    return itemTotal;
}

BillItem Bill::getItem(int index) const
{
    if (index < 0 || index >= itemTotal)
        throw HospitalException(HospitalException::NOT_FOUND, "Bill item not found.");
    return items[index];
}

int Bill::getTotal() const
{
    int total = 0;
    for (int i = 0; i < itemTotal; i++)
        total += items[i].getAmount();
    return total;
}

bool Bill::isPaid() const
{
    return paid;
}

void Bill::markPaid()
{
    if (itemTotal == 0)
        throw HospitalException(HospitalException::NOT_ALLOWED, "Bill has no charges.");
    if (paid)
        throw HospitalException(HospitalException::NOT_ALLOWED, "Bill is already paid.");
    paid = true;
}

void Bill::setPaid(bool p)
{
    paid = p;
}

Bill& Bill::operator+=(const BillItem& item)
{
    if (itemTotal >= MAX_ITEMS)
        throw HospitalException(HospitalException::LIST_FULL,
                                "Bill has too many items.");
    items[itemTotal] = item;
    itemTotal++;
    paid = false;
    return *this;
}

ostream& operator<<(ostream& out, const Bill& bill)
{
    for (int i = 0; i < bill.itemTotal; i++)
        out << "  " << i + 1 << ". " << bill.items[i] << "\n";
    out << "  Total : Rs " << bill.getTotal() << "\n";
    out << "  Status: " << (bill.paid ? "PAID" : "UNPAID") << "\n";
    return out;
}
