#ifndef EMERGENCYDEPARTMENT_H
#define EMERGENCYDEPARTMENT_H

#include <iostream>
#include <string>
#include "Patient.h"
#include "Doctor.h"
#include "Resource.h"
#include "Appointment.h"

class EmergencyDepartment
{
private:
    enum { MAX_PATIENTS = 100, MAX_DOCTORS = 20, MAX_RESOURCES = 40, MAX_APPOINTMENTS = 200 };

    Patient patients[MAX_PATIENTS];
    int patientTotal;
    Doctor doctors[MAX_DOCTORS];
    int doctorTotal;
    Resource* resources[MAX_RESOURCES];
    int resourceTotal;
    Appointment appointments[MAX_APPOINTMENTS];
    int appointmentTotal;

    int findPatientIndex(int patientId) const;
    int findDoctorIndex(int doctorId) const;
    int findResourceIndex(int resourceId) const;
    int findAppointmentIndex(int appointmentId) const;
    int activePatientIndex(int patientId) const;
    bool holdsResource(int patientId) const;
    std::string resourceLabel(int index) const;
    void clearAll();
    void takeDataFrom(EmergencyDepartment& other);
    static int splitLine(std::string line, std::string fields[], int maxFields);

public:
    EmergencyDepartment();
    ~EmergencyDepartment();
    EmergencyDepartment(const EmergencyDepartment&) = delete;
    EmergencyDepartment& operator=(const EmergencyDepartment&) = delete;

    int registerPatient(std::string name, int priority);
    void dischargePatient(int patientId);
    int addDoctor(std::string name, std::string specialty, int fee);
    void addResource(Resource* r);
    void assign(int resourceId, int patientId);
    void release(int resourceId);
    int bookAppointment(int patientId, int doctorId, TimeSlot slot);
    void completeAppointment(int appointmentId);
    void cancelAppointment(int appointmentId);
    void payBill(int patientId);
    int nextWaiting() const;

    int getPatientTotal() const;
    int getDoctorTotal() const;
    int getResourceTotal() const;
    int getAppointmentTotal() const;
    const Patient& getPatient(int index) const;
    const Doctor& getDoctor(int index) const;
    const Resource& getResource(int index) const;
    const Appointment& getAppointment(int index) const;
    const Patient& findPatient(int patientId) const;
    const Doctor& findDoctor(int doctorId) const;

    std::string getPatientStatus(int patientId) const;
    int countWaiting() const;
    int countInTreatment() const;
    int countDischarged() const;
    int countResources(std::string type, bool onlyFree) const;
    int countBookedAppointments() const;
    int getTotalBilled() const;
    int getTotalPaid() const;

    void showStatus(std::ostream& out) const;
    void saveSnapshot(std::string fileName) const;
    void saveBill(int patientId, std::string fileName) const;
    void saveData(std::string fileName) const;
    void loadData(std::string fileName);
};

#endif
