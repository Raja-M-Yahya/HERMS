#include "Doctor.h"
#include "HospitalException.h"
#include "Validator.h"
using namespace std;

int Doctor::doctorCount = 0;

Doctor::Doctor() : Person()
{
    specialty = "";
    fee = 0;
}

Doctor::Doctor(string n, string s, int f) : Person()
{
    setName(n);
    setSpecialty(s);
    setFee(f);
    doctorCount++;
    id = doctorCount;
}

Doctor::Doctor(int i, string n, string s, int f) : Person(i, n)
{
    setSpecialty(s);
    setFee(f);
}

string Doctor::getSpecialty() const
{
    return specialty;
}

void Doctor::setSpecialty(string s)
{
    Validator::checkText(s, 20, "Specialty");
    specialty = s;
}

int Doctor::getFee() const
{
    return fee;
}

void Doctor::setFee(int f)
{
    if (f <= 0 || f > 100000)
        throw HospitalException(HospitalException::INVALID_INPUT,
                                "Doctor fee must be between 1 and 100000.");
    fee = f;
}

string Doctor::getRole() const
{
    return "Doctor";
}

string Doctor::getDetails() const
{
    return specialty;
}

int Doctor::getDoctorCount()
{
    return doctorCount;
}

void Doctor::setDoctorCount(int count)
{
    if (count >= 0)
        doctorCount = count;
}

ostream& operator<<(ostream& out, const Doctor& d)
{
    out << "D" << d.id << " " << d.name << " | " << d.specialty << " | fee Rs " << d.fee;
    return out;
}
