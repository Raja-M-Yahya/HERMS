#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdio>
#include "EmergencyDepartment.h"
#include "Bed.h"
#include "Equipment.h"
#include "HospitalException.h"
#include "Validator.h"
using namespace std;

int failures = 0;
int checks = 0;

void check(bool condition, string name)
{
    checks++;
    if (condition)
        cout << "PASS: " << name << "\n";
    else
    {
        cout << "FAIL: " << name << "\n";
        failures++;
    }
}

void expectCode(HospitalException& e, int code, string name)
{
    check(e.getCode() == code, name + " (error " + to_string(e.getCode()) + ": " + e.getMessage() + ")");
}

void writeFile(string fileName, string text)
{
    ofstream file(fileName.c_str());
    file << text;
}

int main()
{
    EmergencyDepartment d;
    d.addResource(new Bed(101, "Emergency Ward"));
    d.addResource(new Bed(103, "ICU"));
    d.addResource(new Equipment(201, "Ventilator", 2000));

    try { d.addResource(new Equipment(101, "Monitor", 500)); check(false, "duplicate resource ID rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::INVALID_INPUT, "duplicate resource ID rejected"); }

    try { d.registerPatient("   ", 2); check(false, "blank name rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::INVALID_INPUT, "blank name rejected"); }

    try { d.registerPatient("A|B", 2); check(false, "name with | rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::INVALID_INPUT, "name with | rejected"); }

    try { d.registerPatient("Demo", 4); check(false, "priority 4 rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::INVALID_INPUT, "priority 4 rejected"); }

    int a = d.registerPatient("Demo-A", 1);
    int b = d.registerPatient("Demo-B", 3);
    int c = d.registerPatient("Demo-C", 3);
    check(a == 1 && b == 2 && c == 3, "rejected patients do not use an ID");
    check(Patient::getPatientCount() == 3, "static patient counter is 3");
    check(d.findPatient(a).getBill().getTotal() == Patient::REGISTRATION_FEE, "registration fee added to bill");
    check(d.nextWaiting() == b, "higher priority first, tie goes to earlier patient");

    d.assign(101, b);
    d.assign(201, b);
    try { d.assign(101, c); check(false, "occupied resource rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::RESOURCE_BUSY, "occupied resource rejected"); }
    check(d.getPatientStatus(b) == "In treatment", "patient with resources is in treatment");
    check(d.nextWaiting() == c, "patient in treatment is not waiting");
    check(d.countResources("Bed", true) == 1 && d.countResources("Equipment", true) == 0, "free resource counts");

    d.release(101);
    check(d.findPatient(b).getBill().getTotal() == 500 + Bed::GENERAL_CHARGE, "bed charge added on release");
    check(d.nextWaiting() == c, "patient still holding equipment is not waiting");

    d.assign(103, c);
    d.release(103);
    check(d.findPatient(c).getBill().getTotal() == 500 + Bed::ICU_CHARGE, "ICU bed uses its own charge");

    try { d.release(103); check(false, "free resource cannot be released"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::RESOURCE_FREE, "free resource cannot be released"); }

    int doc1 = d.addDoctor("Dr. Sana Malik", "Emergency", 1500);
    int doc2 = d.addDoctor("Dr. Bilal Ahmed", "Cardiology", 2500);
    check(doc1 == 1 && doc2 == 2, "doctor IDs are 1 and 2");

    try { d.addDoctor("Dr. X", "General", 0); check(false, "zero fee rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::INVALID_INPUT, "zero fee rejected"); }

    try { TimeSlot t("25:00"); check(false, "time 25:00 rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::INVALID_INPUT, "time 25:00 rejected"); }

    try { TimeSlot t("1030"); check(false, "time without colon rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::INVALID_INPUT, "time without colon rejected"); }

    check(TimeSlot("9:05").toString() == "09:05", "time is shown with two digits");
    check(TimeSlot(9, 5) < TimeSlot(10, 0) && TimeSlot(9, 5) == TimeSlot("09:05"), "time operators < and ==");

    int ap1 = d.bookAppointment(a, doc1, TimeSlot("10:30"));
    try { d.bookAppointment(c, doc1, TimeSlot("10:30")); check(false, "doctor double booking rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::NOT_ALLOWED, "doctor double booking rejected"); }
    try { d.bookAppointment(a, doc2, TimeSlot("10:30")); check(false, "patient double booking rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::NOT_ALLOWED, "patient double booking rejected"); }
    try { d.bookAppointment(a, 99, TimeSlot("11:00")); check(false, "unknown doctor rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::NOT_FOUND, "unknown doctor rejected"); }

    d.completeAppointment(ap1);
    check(d.findPatient(a).getBill().getTotal() == 500 + 1500, "consultation fee added on completion");
    try { d.completeAppointment(ap1); check(false, "completed appointment cannot complete again"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::NOT_ALLOWED, "completed appointment cannot complete again"); }

    int ap2 = d.bookAppointment(c, doc2, TimeSlot("11:00"));
    d.bookAppointment(b, doc2, TimeSlot("12:00"));
    d.cancelAppointment(ap2);
    check(d.getAppointment(1).getStatus() == Appointment::CANCELLED, "appointment cancelled");
    check(d.countBookedAppointments() == 1, "one booked appointment left");

    d.dischargePatient(b);
    check(d.getPatientStatus(b) == "Discharged", "patient discharged");
    check(d.countResources("Equipment", true) == 1, "discharge frees all resources");
    check(d.findPatient(b).getBill().getTotal() == 500 + 3000 + 2000, "discharge adds equipment charge");
    check(d.countBookedAppointments() == 0, "discharge cancels booked appointments");
    try { d.assign(101, b); check(false, "discharged patient cannot get a resource"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::NOT_ALLOWED, "discharged patient cannot get a resource"); }
    try { d.dischargePatient(b); check(false, "patient cannot be discharged twice"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::NOT_ALLOWED, "patient cannot be discharged twice"); }
    check(d.nextWaiting() == c, "discharged patient is not waiting");

    d.payBill(b);
    check(d.findPatient(b).getBill().isPaid(), "bill marked paid");
    try { d.payBill(b); check(false, "bill cannot be paid twice"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::NOT_ALLOWED, "bill cannot be paid twice"); }
    check(d.getTotalPaid() == 5500 && d.getTotalBilled() == 2000 + 5500 + 8500, "billing totals");

    d.assign(201, c);
    string dataFile = "hospital-test-data.txt";
    d.saveData(dataFile);
    EmergencyDepartment loaded;
    loaded.loadData(dataFile);
    ostringstream before, after;
    d.showStatus(before);
    loaded.showStatus(after);
    check(before.str() == after.str(), "save and load keeps all data");
    check(loaded.findPatient(b).getBill().isPaid() && !loaded.findPatient(c).getBill().isPaid(), "paid flags kept");
    int next = loaded.registerPatient("Demo-D", 2);
    check(next == 4, "IDs continue after load");

    writeFile(dataFile, "HERMS-DATA 1\nPATIENT|1|Demo|2|0\nBED|101|Ward|7\n");
    try { loaded.loadData(dataFile); check(false, "damaged file rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::FILE_ERROR, "damaged file rejected"); }
    check(loaded.getPatientTotal() == 4, "failed load keeps old data");

    writeFile(dataFile, "hello\n");
    try { loaded.loadData(dataFile); check(false, "wrong file type rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::FILE_ERROR, "wrong file type rejected"); }
    remove(dataFile.c_str());

    try { loaded.loadData("missing-file.txt"); check(false, "missing file reported"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::FILE_ERROR, "missing file reported"); }

    string billFile = "hospital-test-bill.txt";
    d.saveBill(b, billFile);
    ifstream bill(billFile.c_str());
    ostringstream billText;
    billText << bill.rdbuf();
    bill.close();
    check(billText.str().find("Total : Rs 5500") != string::npos, "bill file written");
    remove(billFile.c_str());

    try { d.saveSnapshot("missing-folder/child.txt"); check(false, "bad file path reported"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::FILE_ERROR, "bad file path reported"); }

    try { Validator::toNumber("12a", "ID"); check(false, "letters in number rejected"); }
    catch (HospitalException& e) { expectCode(e, HospitalException::INVALID_INPUT, "letters in number rejected"); }

    cout << "\n" << checks - failures << " of " << checks << " checks passed.\n";
    return failures == 0 ? 0 : 1;
}
