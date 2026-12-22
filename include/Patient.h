#ifndef PATIENT_H
#define PATIENT_H

#include <iostream>
#include <string>
#include "Person.h"
#include "Bill.h"

class Patient : public Person
{
private:
    static int patientCount;
    int priority;
    bool discharged;
    Bill bill;

public:
    enum { REGISTRATION_FEE = 500 };

    Patient();
    Patient(std::string n, int p);
    Patient(int i, std::string n, int p, bool d);

    int getPriority() const;
    void setPriority(int p);
    std::string getPriorityName() const;
    bool isDischarged() const;
    void discharge();

    const Bill& getBill() const;
    void addCharge(std::string description, int amount);
    void payBill();
    void setBillPaid(bool p);

    std::string getRole() const;
    std::string getDetails() const;

    static int getPatientCount();
    static void setPatientCount(int count);

    bool operator>(const Patient& other) const;
    friend std::ostream& operator<<(std::ostream& out, const Patient& p);
};

#endif
