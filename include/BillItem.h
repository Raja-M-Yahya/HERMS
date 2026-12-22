#ifndef BILLITEM_H
#define BILLITEM_H

#include <iostream>
#include <string>

class BillItem
{
private:
    std::string description;
    int amount;

public:
    BillItem();
    BillItem(std::string d, int a);

    std::string getDescription() const;
    int getAmount() const;

    friend std::ostream& operator<<(std::ostream& out, const BillItem& item);
};

#endif
