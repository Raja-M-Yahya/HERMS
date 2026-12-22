#include "Patient.h"
#include "HospitalException.h"
using namespace std;

int Patient::patientCount = 0;

Patient::Patient() : Person()
{
    priority = 1;
    discharged = false;
}

Patient::Patient(string n, int p) : Person()
{
    setName(n);
    setPriority(p);
    discharged = false;
    patientCount++;
    id = patientCount;
    bill += BillItem("Registration fee", REGISTRATION_FEE);
}

Patient::Patient(int i, string n, int p, bool d) : Person(i, n)
{
    setPriority(p);
    discharged = d;
}

int Patient::getPriority() const
{
    return priority;
}

void Patient::setPriority(int p)
{
    if (p < 1 || p > 3)
        throw HospitalException(HospitalException::INVALID_INPUT,
                                "Priority must be 1, 2 or 3.");
    priority = p;
}

string Patient::getPriorityName() const
{
    if (priority == 3)
        return "Critical";
    else if (priority == 2)
        return "Urgent";
    else
        return "Routine";
}

bool Patient::isDischarged() const
{
    return discharged;
}

void Patient::discharge()
{
    if (discharged)
        throw HospitalException(HospitalException::NOT_ALLOWED,
                                "Patient is already discharged.");
    discharged = true;
}

const Bill& Patient::getBill() const
{
    return bill;
}

void Patient::addCharge(string description, int amount)
{
    bill += BillItem(description, amount);
}

void Patient::payBill()
{
    bill.markPaid();
}

void Patient::setBillPaid(bool p)
{
    bill.setPaid(p);
}

string Patient::getRole() const
{
    return "Patient";
}

string Patient::getDetails() const
{
    return getPriorityName();
}

int Patient::getPatientCount()
{
    return patientCount;
}

void Patient::setPatientCount(int count)
{
    if (count >= 0)
        patientCount = count;
}

bool Patient::operator>(const Patient& other) const
{
    return priority > other.priority;
}

ostream& operator<<(ostream& out, const Patient& p)
{
    out << "P" << p.id << " " << p.name << " | " << p.getPriorityName()
        << (p.discharged ? " | discharged" : "");
    return out;
}
