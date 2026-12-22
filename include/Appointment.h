#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <iostream>
#include <string>
#include "TimeSlot.h"

class Appointment
{
private:
    static int appointmentCount;
    int id;
    int patientId;
    int doctorId;
    TimeSlot slot;
    int status;

public:
    enum { BOOKED = 0, COMPLETED = 1, CANCELLED = 2 };

    Appointment();
    Appointment(int p, int d, TimeSlot t);
    Appointment(int i, int p, int d, TimeSlot t, int s);

    int getId() const;
    int getPatientId() const;
    int getDoctorId() const;
    TimeSlot getSlot() const;
    int getStatus() const;
    std::string getStatusName() const;
    bool isBooked() const;

    void complete();
    void cancel();

    static int getAppointmentCount();
    static void setAppointmentCount(int count);

    friend std::ostream& operator<<(std::ostream& out, const Appointment& a);
};

#endif
