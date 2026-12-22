#include "Appointment.h"
#include "HospitalException.h"
using namespace std;

int Appointment::appointmentCount = 0;

Appointment::Appointment()
{
    id = 0;
    patientId = 0;
    doctorId = 0;
    status = BOOKED;
}

Appointment::Appointment(int p, int d, TimeSlot t) : slot(t)
{
    if (p <= 0 || d <= 0)
        throw HospitalException(HospitalException::INVALID_INPUT,
                                "Patient and doctor IDs must be positive.");
    patientId = p;
    doctorId = d;
    status = BOOKED;
    appointmentCount++;
    id = appointmentCount;
}

Appointment::Appointment(int i, int p, int d, TimeSlot t, int s) : slot(t)
{
    if (i <= 0 || p <= 0 || d <= 0 || s < BOOKED || s > CANCELLED)
        throw HospitalException(HospitalException::INVALID_INPUT,
                                "Appointment data is not valid.");
    id = i;
    patientId = p;
    doctorId = d;
    status = s;
}

int Appointment::getId() const
{
    return id;
}

int Appointment::getPatientId() const
{
    return patientId;
}

int Appointment::getDoctorId() const
{
    return doctorId;
}

TimeSlot Appointment::getSlot() const
{
    return slot;
}

int Appointment::getStatus() const
{
    return status;
}

string Appointment::getStatusName() const
{
    if (status == COMPLETED)
        return "Completed";
    else if (status == CANCELLED)
        return "Cancelled";
    else
        return "Booked";
}

bool Appointment::isBooked() const
{
    return status == BOOKED;
}

void Appointment::complete()
{
    if (status != BOOKED)
        throw HospitalException(HospitalException::NOT_ALLOWED,
                                "Only a booked appointment can be completed.");
    status = COMPLETED;
}

void Appointment::cancel()
{
    if (status != BOOKED)
        throw HospitalException(HospitalException::NOT_ALLOWED,
                                "Only a booked appointment can be cancelled.");
    status = CANCELLED;
}

int Appointment::getAppointmentCount()
{
    return appointmentCount;
}

void Appointment::setAppointmentCount(int count)
{
    if (count >= 0)
        appointmentCount = count;
}

ostream& operator<<(ostream& out, const Appointment& a)
{
    out << "A" << a.id << " " << a.slot << " | P" << a.patientId
        << " with D" << a.doctorId << " | " << a.getStatusName();
    return out;
}
