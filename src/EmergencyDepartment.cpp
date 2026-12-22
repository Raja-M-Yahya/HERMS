#include <fstream>
#include <sstream>
#include "EmergencyDepartment.h"
#include "HospitalException.h"
#include "Validator.h"
#include "Bed.h"
#include "Equipment.h"
using namespace std;

EmergencyDepartment::EmergencyDepartment()
{
    patientTotal = 0;
    doctorTotal = 0;
    resourceTotal = 0;
    appointmentTotal = 0;
    for (int i = 0; i < MAX_RESOURCES; i++)
        resources[i] = NULL;
}

EmergencyDepartment::~EmergencyDepartment()
{
    clearAll();
}

void EmergencyDepartment::clearAll()
{
    for (int i = 0; i < resourceTotal; i++)
    {
        delete resources[i];
        resources[i] = NULL;
    }
    patientTotal = 0;
    doctorTotal = 0;
    resourceTotal = 0;
    appointmentTotal = 0;
}

int EmergencyDepartment::findPatientIndex(int patientId) const
{
    for (int i = 0; i < patientTotal; i++)
    {
        if (patients[i].getId() == patientId)
            return i;
    }
    return -1;
}

int EmergencyDepartment::findDoctorIndex(int doctorId) const
{
    for (int i = 0; i < doctorTotal; i++)
    {
        if (doctors[i].getId() == doctorId)
            return i;
    }
    return -1;
}

int EmergencyDepartment::findResourceIndex(int resourceId) const
{
    for (int i = 0; i < resourceTotal; i++)
    {
        if (resources[i]->getId() == resourceId)
            return i;
    }
    return -1;
}

int EmergencyDepartment::findAppointmentIndex(int appointmentId) const
{
    for (int i = 0; i < appointmentTotal; i++)
    {
        if (appointments[i].getId() == appointmentId)
            return i;
    }
    return -1;
}

int EmergencyDepartment::activePatientIndex(int patientId) const
{
    int p = findPatientIndex(patientId);
    if (p == -1)
        throw HospitalException(HospitalException::NOT_FOUND, "Patient ID not found.");
    if (patients[p].isDischarged())
        throw HospitalException(HospitalException::NOT_ALLOWED, "Patient is already discharged.");
    return p;
}

bool EmergencyDepartment::holdsResource(int patientId) const
{
    for (int i = 0; i < resourceTotal; i++)
    {
        if (resources[i]->getOccupantId() == patientId)
            return true;
    }
    return false;
}

string EmergencyDepartment::resourceLabel(int index) const
{
    return resources[index]->getType() + " #" + to_string(resources[index]->getId()) +
           " (" + resources[index]->getDetails() + ")";
}

int EmergencyDepartment::registerPatient(string name, int priority)
{
    if (patientTotal >= MAX_PATIENTS)
        throw HospitalException(HospitalException::LIST_FULL, "Patient list is full.");
    Patient p(name, priority);
    patients[patientTotal] = p;
    patientTotal++;
    return p.getId();
}

void EmergencyDepartment::dischargePatient(int patientId)
{
    int p = activePatientIndex(patientId);
    for (int i = 0; i < resourceTotal; i++)
    {
        if (resources[i]->getOccupantId() == patientId)
            release(resources[i]->getId());
    }
    for (int i = 0; i < appointmentTotal; i++)
    {
        if (appointments[i].getPatientId() == patientId && appointments[i].isBooked())
            appointments[i].cancel();
    }
    patients[p].discharge();
}

int EmergencyDepartment::addDoctor(string name, string specialty, int fee)
{
    if (doctorTotal >= MAX_DOCTORS)
        throw HospitalException(HospitalException::LIST_FULL, "Doctor list is full.");
    Doctor d(name, specialty, fee);
    doctors[doctorTotal] = d;
    doctorTotal++;
    return d.getId();
}

void EmergencyDepartment::addResource(Resource* r)
{
    if (r == NULL)
        throw HospitalException(HospitalException::INVALID_INPUT, "Resource is required.");
    if (findResourceIndex(r->getId()) != -1)
    {
        delete r;
        throw HospitalException(HospitalException::INVALID_INPUT, "Resource ID already exists.");
    }
    if (resourceTotal >= MAX_RESOURCES)
    {
        delete r;
        throw HospitalException(HospitalException::LIST_FULL, "Resource list is full.");
    }
    resources[resourceTotal] = r;
    resourceTotal++;
}

void EmergencyDepartment::assign(int resourceId, int patientId)
{
    int r = findResourceIndex(resourceId);
    if (r == -1)
        throw HospitalException(HospitalException::NOT_FOUND, "Resource ID not found.");
    activePatientIndex(patientId);
    resources[r]->assignTo(patientId);
}

void EmergencyDepartment::release(int resourceId)
{
    int r = findResourceIndex(resourceId);
    if (r == -1)
        throw HospitalException(HospitalException::NOT_FOUND,
                                "Resource ID not found.");
    if (resources[r]->isFree())
        throw HospitalException(HospitalException::RESOURCE_FREE,
                                "Resource is already free.");
    int p = findPatientIndex(resources[r]->getOccupantId());
    if (p != -1)
        patients[p].addCharge(resourceLabel(r), resources[r]->getCharge());
    resources[r]->release();
}

int EmergencyDepartment::bookAppointment(int patientId, int doctorId, TimeSlot slot)
{
    activePatientIndex(patientId);
    if (findDoctorIndex(doctorId) == -1)
        throw HospitalException(HospitalException::NOT_FOUND, "Doctor ID not found.");
    if (appointmentTotal >= MAX_APPOINTMENTS)
        throw HospitalException(HospitalException::LIST_FULL, "Appointment list is full.");
    for (int i = 0; i < appointmentTotal; i++)
    {
        if (!appointments[i].isBooked() || !(appointments[i].getSlot() == slot))
            continue;
        if (appointments[i].getDoctorId() == doctorId)
            throw HospitalException(HospitalException::NOT_ALLOWED,
                                    "Doctor already has an appointment at " + slot.toString() + ".");
        if (appointments[i].getPatientId() == patientId)
            throw HospitalException(HospitalException::NOT_ALLOWED,
                                    "Patient already has an appointment at " + slot.toString() + ".");
    }
    Appointment a(patientId, doctorId, slot);
    appointments[appointmentTotal] = a;
    appointmentTotal++;
    return a.getId();
}

void EmergencyDepartment::completeAppointment(int appointmentId)
{
    int a = findAppointmentIndex(appointmentId);
    if (a == -1)
        throw HospitalException(HospitalException::NOT_FOUND, "Appointment ID not found.");
    if (!appointments[a].isBooked())
        throw HospitalException(HospitalException::NOT_ALLOWED,
                                "Only a booked appointment can be completed.");
    int p = activePatientIndex(appointments[a].getPatientId());
    int d = findDoctorIndex(appointments[a].getDoctorId());
    if (d == -1)
        throw HospitalException(HospitalException::NOT_FOUND, "Doctor ID not found.");
    patients[p].addCharge("Consultation - " + doctors[d].getName(), doctors[d].getFee());
    appointments[a].complete();
}

void EmergencyDepartment::cancelAppointment(int appointmentId)
{
    int a = findAppointmentIndex(appointmentId);
    if (a == -1)
        throw HospitalException(HospitalException::NOT_FOUND, "Appointment ID not found.");
    appointments[a].cancel();
}

void EmergencyDepartment::payBill(int patientId)
{
    int p = findPatientIndex(patientId);
    if (p == -1)
        throw HospitalException(HospitalException::NOT_FOUND, "Patient ID not found.");
    patients[p].payBill();
}

int EmergencyDepartment::nextWaiting() const
{
    int best = -1;
    for (int i = 0; i < patientTotal; i++)
    {
        if (patients[i].isDischarged() || holdsResource(patients[i].getId()))
            continue;
        if (best == -1 || patients[i] > patients[best])
            best = i;
    }
    if (best == -1)
        return 0;
    return patients[best].getId();
}

int EmergencyDepartment::getPatientTotal() const
{
    return patientTotal;
}

int EmergencyDepartment::getDoctorTotal() const
{
    return doctorTotal;
}

int EmergencyDepartment::getResourceTotal() const
{
    return resourceTotal;
}

int EmergencyDepartment::getAppointmentTotal() const
{
    return appointmentTotal;
}

const Patient& EmergencyDepartment::getPatient(int index) const
{
    if (index < 0 || index >= patientTotal)
        throw HospitalException(HospitalException::NOT_FOUND, "Patient not found.");
    return patients[index];
}

const Doctor& EmergencyDepartment::getDoctor(int index) const
{
    if (index < 0 || index >= doctorTotal)
        throw HospitalException(HospitalException::NOT_FOUND, "Doctor not found.");
    return doctors[index];
}

const Resource& EmergencyDepartment::getResource(int index) const
{
    if (index < 0 || index >= resourceTotal)
        throw HospitalException(HospitalException::NOT_FOUND, "Resource not found.");
    return *resources[index];
}

const Appointment& EmergencyDepartment::getAppointment(int index) const
{
    if (index < 0 || index >= appointmentTotal)
        throw HospitalException(HospitalException::NOT_FOUND, "Appointment not found.");
    return appointments[index];
}

const Patient& EmergencyDepartment::findPatient(int patientId) const
{
    int p = findPatientIndex(patientId);
    if (p == -1)
        throw HospitalException(HospitalException::NOT_FOUND, "Patient ID not found.");
    return patients[p];
}

const Doctor& EmergencyDepartment::findDoctor(int doctorId) const
{
    int d = findDoctorIndex(doctorId);
    if (d == -1)
        throw HospitalException(HospitalException::NOT_FOUND, "Doctor ID not found.");
    return doctors[d];
}

string EmergencyDepartment::getPatientStatus(int patientId) const
{
    const Patient& p = findPatient(patientId);
    if (p.isDischarged())
        return "Discharged";
    if (holdsResource(patientId))
        return "In treatment";
    return "Waiting";
}

int EmergencyDepartment::countWaiting() const
{
    int count = 0;
    for (int i = 0; i < patientTotal; i++)
    {
        if (!patients[i].isDischarged() && !holdsResource(patients[i].getId()))
            count++;
    }
    return count;
}

int EmergencyDepartment::countInTreatment() const
{
    int count = 0;
    for (int i = 0; i < patientTotal; i++)
    {
        if (!patients[i].isDischarged() && holdsResource(patients[i].getId()))
            count++;
    }
    return count;
}

int EmergencyDepartment::countDischarged() const
{
    int count = 0;
    for (int i = 0; i < patientTotal; i++)
    {
        if (patients[i].isDischarged())
            count++;
    }
    return count;
}

int EmergencyDepartment::countResources(string type, bool onlyFree) const
{
    int count = 0;
    for (int i = 0; i < resourceTotal; i++)
    {
        if (resources[i]->getType() == type && (!onlyFree || resources[i]->isFree()))
            count++;
    }
    return count;
}

int EmergencyDepartment::countBookedAppointments() const
{
    int count = 0;
    for (int i = 0; i < appointmentTotal; i++)
    {
        if (appointments[i].isBooked())
            count++;
    }
    return count;
}

int EmergencyDepartment::getTotalBilled() const
{
    int total = 0;
    for (int i = 0; i < patientTotal; i++)
        total += patients[i].getBill().getTotal();
    return total;
}

int EmergencyDepartment::getTotalPaid() const
{
    int total = 0;
    for (int i = 0; i < patientTotal; i++)
    {
        if (patients[i].getBill().isPaid())
            total += patients[i].getBill().getTotal();
    }
    return total;
}

void EmergencyDepartment::showStatus(ostream& out) const
{
    out << "Patients\n";
    for (int i = 0; i < patientTotal; i++)
        out << "  " << patients[i] << " | " << getPatientStatus(patients[i].getId())
            << " | bill Rs " << patients[i].getBill().getTotal() << "\n";
    out << "Doctors\n";
    for (int i = 0; i < doctorTotal; i++)
        out << "  " << doctors[i] << "\n";
    out << "Resources\n";
    for (int i = 0; i < resourceTotal; i++)
        out << "  " << *resources[i] << "\n";
    out << "Appointments\n";
    for (int i = 0; i < appointmentTotal; i++)
        out << "  " << appointments[i] << "\n";
    int next = nextWaiting();
    if (next == 0)
        out << "Next waiting: none\n";
    else
        out << "Next waiting: patient P" << next << "\n";
}

void EmergencyDepartment::saveSnapshot(string fileName) const
{
    ofstream file(fileName.c_str());
    if (!file)
        throw HospitalException(HospitalException::FILE_ERROR, "Could not open the snapshot file.");
    showStatus(file);
    file.close();
    if (!file)
        throw HospitalException(HospitalException::FILE_ERROR, "Could not finish writing the snapshot file.");
}

void EmergencyDepartment::saveBill(int patientId, string fileName) const
{
    const Patient& p = findPatient(patientId);
    ofstream file(fileName.c_str());
    if (!file)
        throw HospitalException(HospitalException::FILE_ERROR, "Could not open the bill file.");
    file << "Hospital Emergency and Resource Management\n";
    file << "Bill for " << p << "\n";
    file << "Status: " << getPatientStatus(patientId) << "\n\n";
    file << p.getBill();
    file.close();
    if (!file)
        throw HospitalException(HospitalException::FILE_ERROR, "Could not finish writing the bill file.");
}

void EmergencyDepartment::saveData(string fileName) const
{
    ofstream file(fileName.c_str());
    if (!file)
        throw HospitalException(HospitalException::FILE_ERROR, "Could not open the data file.");
    file << "HERMS-DATA 1\n";
    for (int i = 0; i < patientTotal; i++)
    {
        const Patient& p = patients[i];
        file << "PATIENT|" << p.getId() << "|" << p.getName() << "|" << p.getPriority()
             << "|" << (p.isDischarged() ? 1 : 0) << "\n";
        const Bill& bill = p.getBill();
        for (int j = 0; j < bill.getItemCount(); j++)
            file << "CHARGE|" << p.getId() << "|" << bill.getItem(j).getDescription()
                 << "|" << bill.getItem(j).getAmount() << "\n";
        if (bill.isPaid())
            file << "PAID|" << p.getId() << "\n";
    }
    for (int i = 0; i < doctorTotal; i++)
        file << "DOCTOR|" << doctors[i].getId() << "|" << doctors[i].getName() << "|"
             << doctors[i].getSpecialty() << "|" << doctors[i].getFee() << "\n";
    for (int i = 0; i < resourceTotal; i++)
    {
        if (resources[i]->getType() == "Bed")
            file << "BED|" << resources[i]->getId() << "|" << resources[i]->getDetails();
        else
            file << "EQUIPMENT|" << resources[i]->getId() << "|" << resources[i]->getDetails()
                 << "|" << resources[i]->getCharge();
        file << "|" << resources[i]->getOccupantId() << "\n";
    }
    for (int i = 0; i < appointmentTotal; i++)
    {
        const Appointment& a = appointments[i];
        file << "APPOINTMENT|" << a.getId() << "|" << a.getPatientId() << "|" << a.getDoctorId()
             << "|" << a.getSlot().getHour() << "|" << a.getSlot().getMinute() << "|"
             << a.getStatus() << "\n";
    }
    file.close();
    if (!file)
        throw HospitalException(HospitalException::FILE_ERROR, "Could not finish writing the data file.");
}

int EmergencyDepartment::splitLine(string line, string fields[], int maxFields)
{
    if (line != "" && line[line.length() - 1] == '\r')
        line.erase(line.length() - 1);
    stringstream input(line);
    string field;
    int count = 0;
    while (getline(input, field, '|'))
    {
        if (count >= maxFields)
            return maxFields + 1;
        fields[count] = field;
        count++;
    }
    return count;
}

void EmergencyDepartment::takeDataFrom(EmergencyDepartment& other)
{
    clearAll();
    for (int i = 0; i < other.patientTotal; i++)
        patients[i] = other.patients[i];
    for (int i = 0; i < other.doctorTotal; i++)
        doctors[i] = other.doctors[i];
    for (int i = 0; i < other.appointmentTotal; i++)
        appointments[i] = other.appointments[i];
    for (int i = 0; i < other.resourceTotal; i++)
    {
        resources[i] = other.resources[i];
        other.resources[i] = NULL;
    }
    patientTotal = other.patientTotal;
    doctorTotal = other.doctorTotal;
    appointmentTotal = other.appointmentTotal;
    resourceTotal = other.resourceTotal;
    other.resourceTotal = 0;
}

void EmergencyDepartment::loadData(string fileName)
{
    ifstream file(fileName.c_str());
    if (!file)
        throw HospitalException(HospitalException::FILE_ERROR, "Could not open the data file.");

    EmergencyDepartment* temp = new EmergencyDepartment;
    int lineNumber = 1;
    try
    {
        string line;
        if (!getline(file, line))
            throw HospitalException(HospitalException::FILE_ERROR, "File is empty.");
        if (line.find("HERMS-DATA 1") != 0)
            throw HospitalException(HospitalException::FILE_ERROR, "This is not a hospital data file.");

        string f[8];
        while (getline(file, line))
        {
            lineNumber++;
            int count = splitLine(line, f, 7);
            if (count == 0)
                continue;

            if (f[0] == "PATIENT" && count == 5)
            {
                int id = Validator::toNumber(f[1], "Patient ID");
                if (temp->findPatientIndex(id) != -1 || temp->patientTotal >= MAX_PATIENTS)
                    throw HospitalException(HospitalException::FILE_ERROR, "Repeated patient ID.");
                Patient p(id, f[2], Validator::toNumber(f[3], "Priority"), f[4] == "1");
                temp->patients[temp->patientTotal] = p;
                temp->patientTotal++;
            }
            else if (f[0] == "CHARGE" && count == 4)
            {
                int p = temp->findPatientIndex(Validator::toNumber(f[1], "Patient ID"));
                if (p == -1)
                    throw HospitalException(HospitalException::FILE_ERROR, "Charge for unknown patient.");
                temp->patients[p].addCharge(f[2], Validator::toNumber(f[3], "Amount"));
            }
            else if (f[0] == "PAID" && count == 2)
            {
                int p = temp->findPatientIndex(Validator::toNumber(f[1], "Patient ID"));
                if (p == -1)
                    throw HospitalException(HospitalException::FILE_ERROR, "Payment for unknown patient.");
                temp->patients[p].setBillPaid(true);
            }
            else if (f[0] == "DOCTOR" && count == 5)
            {
                int id = Validator::toNumber(f[1], "Doctor ID");
                if (temp->findDoctorIndex(id) != -1 || temp->doctorTotal >= MAX_DOCTORS)
                    throw HospitalException(HospitalException::FILE_ERROR, "Repeated doctor ID.");
                Doctor d(id, f[2], f[3], Validator::toNumber(f[4], "Fee"));
                temp->doctors[temp->doctorTotal] = d;
                temp->doctorTotal++;
            }
            else if ((f[0] == "BED" && count == 4) || (f[0] == "EQUIPMENT" && count == 5))
            {
                int id = Validator::toNumber(f[1], "Resource ID");
                int occupant = Validator::toNumber(f[count - 1], "Occupant ID");
                if (f[0] == "BED")
                    temp->addResource(new Bed(id, f[2]));
                else
                    temp->addResource(new Equipment(id, f[2], Validator::toNumber(f[3], "Usage fee")));
                if (occupant != 0)
                    temp->assign(id, occupant);
            }
            else if (f[0] == "APPOINTMENT" && count == 7)
            {
                int id = Validator::toNumber(f[1], "Appointment ID");
                int patientId = Validator::toNumber(f[2], "Patient ID");
                int doctorId = Validator::toNumber(f[3], "Doctor ID");
                int status = Validator::toNumber(f[6], "Status");
                if (temp->findAppointmentIndex(id) != -1 || temp->appointmentTotal >= MAX_APPOINTMENTS)
                    throw HospitalException(HospitalException::FILE_ERROR, "Repeated appointment ID.");
                if (temp->findPatientIndex(patientId) == -1 || temp->findDoctorIndex(doctorId) == -1)
                    throw HospitalException(HospitalException::FILE_ERROR, "Appointment has unknown IDs.");
                if (status == Appointment::BOOKED)
                    temp->activePatientIndex(patientId);
                TimeSlot slot(Validator::toNumber(f[4], "Hour"), Validator::toNumber(f[5], "Minute"));
                Appointment a(id, patientId, doctorId, slot, status);
                temp->appointments[temp->appointmentTotal] = a;
                temp->appointmentTotal++;
            }
            else
            {
                throw HospitalException(HospitalException::FILE_ERROR, "Unknown record.");
            }
        }
    }
    catch (HospitalException& e)
    {
        delete temp;
        throw HospitalException(HospitalException::FILE_ERROR,
                                "Data file damaged at line " + to_string(lineNumber) + ": " + e.getMessage());
    }

    takeDataFrom(*temp);
    delete temp;

    int maxPatient = 0, maxDoctor = 0, maxAppointment = 0;
    for (int i = 0; i < patientTotal; i++)
        if (patients[i].getId() > maxPatient)
            maxPatient = patients[i].getId();
    for (int i = 0; i < doctorTotal; i++)
        if (doctors[i].getId() > maxDoctor)
            maxDoctor = doctors[i].getId();
    for (int i = 0; i < appointmentTotal; i++)
        if (appointments[i].getId() > maxAppointment)
            maxAppointment = appointments[i].getId();
    Patient::setPatientCount(maxPatient);
    Doctor::setDoctorCount(maxDoctor);
    Appointment::setAppointmentCount(maxAppointment);
}
