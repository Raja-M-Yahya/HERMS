#ifndef DOCTOR_H
#define DOCTOR_H

#include <iostream>
#include <string>
#include "Person.h"

class Doctor : public Person
{
private:
    static int doctorCount;
    std::string specialty;
    int fee;

public:
    Doctor();
    Doctor(std::string n, std::string s, int f);
    Doctor(int i, std::string n, std::string s, int f);

    std::string getSpecialty() const;
    void setSpecialty(std::string s);
    int getFee() const;
    void setFee(int f);

    std::string getRole() const;
    std::string getDetails() const;

    static int getDoctorCount();
    static void setDoctorCount(int count);

    friend std::ostream& operator<<(std::ostream& out, const Doctor& d);
};

#endif
