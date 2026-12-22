#ifndef BILL_H
#define BILL_H

#include <iostream>
#include "BillItem.h"

class Bill
{
private:
    enum { MAX_ITEMS = 30 };
    BillItem items[MAX_ITEMS];
    int itemTotal;
    bool paid;

public:
    Bill();

    int getItemCount() const;
    BillItem getItem(int index) const;
    int getTotal() const;
    bool isPaid() const;
    void markPaid();
    void setPaid(bool p);

    Bill& operator+=(const BillItem& item);
    friend std::ostream& operator<<(std::ostream& out, const Bill& bill);
};

#endif
