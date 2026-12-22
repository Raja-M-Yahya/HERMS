#include "DoctorScreen.h"
#include "Theme.h"
#include "Validator.h"
using namespace std;

const float DOCTOR_PANEL_HEIGHT = 228;
const float APPOINTMENT_PANEL_Y = CONTENT_Y + 244;
const float APPOINTMENT_PANEL_HEIGHT = 584 - 244;
const int DOCTOR_ROWS = 3;
const int APPOINTMENT_ROWS = 6;

DoctorScreen::DoctorScreen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s)
    : Screen(d, f, b, s)
{
    float x = CONTENT_X + 20;
    nameBox.setup(font, "Doctor name", "e.g. Dr. Sana Malik", x, CONTENT_Y + 82, 290, 24, TextBox::TEXT_INPUT);
    specialtyBox.setup(font, "Specialty", "e.g. Cardiology", x, CONTENT_Y + 148, 180, 20, TextBox::TEXT_INPUT);
    feeBox.setup(font, "Fee (Rs)", "e.g. 1500", x + 190, CONTENT_Y + 148, 100, 6, TextBox::NUMBER_INPUT);
    addButton.setup(boldFont, "Add doctor", x, CONTENT_Y + 196, 290, 42, 15);

    float y = CONTENT_Y + 266;
    patientBox.setup(font, "Patient ID", "e.g. 1", x, y + 62, 90, 6, TextBox::NUMBER_INPUT);
    doctorBox.setup(font, "Doctor ID", "e.g. 1", x + 100, y + 62, 90, 4, TextBox::NUMBER_INPUT);
    timeBox.setup(font, "Time", "10:30", x + 200, y + 62, 90, 5, TextBox::TIME_INPUT);
    bookButton.setup(boldFont, "Book appointment", x, y + 110, 290, 42, 15);
    appointmentBox.setup(font, "Appointment ID (or click a row)", "e.g. 1", x, y + 198, 290, 6, TextBox::NUMBER_INPUT);
    completeButton.setup(boldFont, "Complete", x, y + 246, 142, 42, 15);
    completeButton.setColors(SUCCESS_COLOR, SUCCESS_HOVER, sf::Color::White);
    cancelButton.setup(boldFont, "Cancel", x + 148, y + 246, 142, 42, 15);
    cancelButton.setColors(DANGER_COLOR, DANGER_HOVER, sf::Color::White);

    selectedDoctorId = 0;
    selectedAppointmentId = 0;
    doctorScroll = 0;
    appointmentScroll = 0;
}

string DoctorScreen::getTitle() const
{
    return "Doctors and Appointments";
}

bool DoctorScreen::comesBefore(const Appointment& a, const Appointment& b) const
{
    if (a.isBooked() && !b.isBooked())
        return true;
    if (a.isBooked() && b.isBooked())
        return a.getSlot() < b.getSlot();
    return false;
}

int DoctorScreen::sortedAppointments(int order[], int maxCount) const
{
    int count = 0;
    for (int i = 0; i < department.getAppointmentTotal() && count < maxCount; i++)
    {
        order[count] = i;
        count++;
    }
    for (int i = 1; i < count; i++)
    {
        int key = order[i];
        int j = i - 1;
        while (j >= 0 && comesBefore(department.getAppointment(key), department.getAppointment(order[j])))
        {
            order[j + 1] = order[j];
            j--;
        }
        order[j + 1] = key;
    }
    return count;
}

int DoctorScreen::countBookedFor(int doctorId) const
{
    int count = 0;
    for (int i = 0; i < department.getAppointmentTotal(); i++)
    {
        const Appointment& a = department.getAppointment(i);
        if (a.getDoctorId() == doctorId && a.isBooked())
            count++;
    }
    return count;
}

void DoctorScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    nameBox.handleEvent(event, mouse);
    specialtyBox.handleEvent(event, mouse);
    feeBox.handleEvent(event, mouse);
    patientBox.handleEvent(event, mouse);
    doctorBox.handleEvent(event, mouse);
    timeBox.handleEvent(event, mouse);
    appointmentBox.handleEvent(event, mouse);

    if (event.type == sf::Event::MouseWheelScrolled && mouse.x >= RIGHT_PANEL_X)
    {
        if (mouse.y < APPOINTMENT_PANEL_Y)
            doctorScroll = scrollBy(doctorScroll, event.mouseWheelScroll.delta,
                                    department.getDoctorTotal(), DOCTOR_ROWS);
        else
            appointmentScroll = scrollBy(appointmentScroll, event.mouseWheelScroll.delta,
                                         department.getAppointmentTotal(), APPOINTMENT_ROWS);
        return;
    }

    if (event.type != sf::Event::MouseButtonPressed || event.mouseButton.button != sf::Mouse::Left)
        return;

    if (addButton.isClicked(event, mouse))
    {
        int id = department.addDoctor(nameBox.getValue(), specialtyBox.getValue(),
                                      Validator::toNumber(feeBox.getValue(), "Fee"));
        status.showMessage("Added doctor D" + to_string(id) + ".", StatusBar::SUCCESS);
        nameBox.clear();
        specialtyBox.clear();
        feeBox.clear();
        if (department.getDoctorTotal() > DOCTOR_ROWS)
            doctorScroll = department.getDoctorTotal() - DOCTOR_ROWS;
    }

    if (bookButton.isClicked(event, mouse))
    {
        int patientId = Validator::toNumber(patientBox.getValue(), "Patient ID");
        int doctorId = Validator::toNumber(doctorBox.getValue(), "Doctor ID");
        TimeSlot slot(timeBox.getValue());
        int id = department.bookAppointment(patientId, doctorId, slot);
        status.showMessage("Booked appointment A" + to_string(id) + " at " + slot.toString() + " for P" +
                           to_string(patientId) + " with " + department.findDoctor(doctorId).getName() + ".",
                           StatusBar::SUCCESS);
        patientBox.clear();
        doctorBox.clear();
        timeBox.clear();
    }

    if (completeButton.isClicked(event, mouse))
    {
        int id = Validator::toNumber(appointmentBox.getValue(), "Appointment ID");
        department.completeAppointment(id);
        status.showMessage("Appointment A" + to_string(id) + " completed. Doctor's fee added to the bill.",
                           StatusBar::SUCCESS);
    }

    if (cancelButton.isClicked(event, mouse))
    {
        int id = Validator::toNumber(appointmentBox.getValue(), "Appointment ID");
        department.cancelAppointment(id);
        status.showMessage("Appointment A" + to_string(id) + " cancelled.", StatusBar::SUCCESS);
    }

    int doctorRow = rowAt(mouse, RIGHT_PANEL_X, CONTENT_Y + 80, RIGHT_PANEL_WIDTH, doctorScroll,
                          department.getDoctorTotal(), DOCTOR_ROWS);
    if (doctorRow != -1)
    {
        selectedDoctorId = department.getDoctor(doctorRow).getId();
        doctorBox.setValue(to_string(selectedDoctorId));
    }

    int order[200];
    int count = sortedAppointments(order, 200);
    int appointmentRow = rowAt(mouse, RIGHT_PANEL_X, APPOINTMENT_PANEL_Y + 80, RIGHT_PANEL_WIDTH,
                               appointmentScroll, count, APPOINTMENT_ROWS);
    if (appointmentRow != -1)
    {
        const Appointment& a = department.getAppointment(order[appointmentRow]);
        selectedAppointmentId = a.getId();
        appointmentBox.setValue(to_string(a.getId()));
    }
}

void DoctorScreen::update(sf::Vector2f mouse)
{
    addButton.update(mouse);
    bookButton.update(mouse);
    completeButton.update(mouse);
    cancelButton.update(mouse);
}

void DoctorScreen::draw(sf::RenderWindow& window)
{
    float x = CONTENT_X + 20;
    drawPanel(window, CONTENT_X, CONTENT_Y, LEFT_PANEL_WIDTH, 252, "Add doctor");
    nameBox.draw(window);
    specialtyBox.draw(window);
    feeBox.draw(window);
    addButton.draw(window);

    float y = CONTENT_Y + 266;
    drawPanel(window, CONTENT_X, y, LEFT_PANEL_WIDTH, 584 - 266, "Appointments");
    patientBox.draw(window);
    doctorBox.draw(window);
    timeBox.draw(window);
    bookButton.draw(window);
    appointmentBox.draw(window);
    completeButton.draw(window);
    cancelButton.draw(window);
    drawText(window, "Complete adds the doctor's fee to the bill.", x, y + 296, 13, TEXT_MUTED);

    float tx = RIGHT_PANEL_X;
    drawPanel(window, tx, CONTENT_Y, RIGHT_PANEL_WIDTH, DOCTOR_PANEL_HEIGHT, "Doctors");
    float headerY = CONTENT_Y + 42;
    drawText(window, "ID", tx + 20, headerY + 14, 13, TEXT_MUTED, true);
    drawText(window, "NAME", tx + 80, headerY + 14, 13, TEXT_MUTED, true);
    drawText(window, "SPECIALTY", tx + 300, headerY + 14, 13, TEXT_MUTED, true);
    drawText(window, "FEE (RS)", tx + 455, headerY + 14, 13, TEXT_MUTED, true);
    drawText(window, "BOOKED", tx + 565, headerY + 14, 13, TEXT_MUTED, true);

    int doctors = department.getDoctorTotal();
    if (doctors == 0)
        drawText(window, "No doctors yet. Add one on the left.", tx + 20, CONTENT_Y + 88, 15, TEXT_MUTED);
    for (int i = 0; i < DOCTOR_ROWS && doctorScroll + i < doctors; i++)
    {
        const Doctor& doc = department.getDoctor(doctorScroll + i);
        float ry = CONTENT_Y + 80 + i * ROW_HEIGHT;
        drawRowBackground(window, tx + 1, ry, RIGHT_PANEL_WIDTH - 2, i % 2 == 1, doc.getId() == selectedDoctorId);
        drawText(window, "D" + to_string(doc.getId()), tx + 20, ry + 8, 15, TEXT_DARK, true);
        drawText(window, fitText(doc.getName(), 15, 210), tx + 80, ry + 8, 15, TEXT_DARK);
        drawText(window, fitText(doc.getSpecialty(), 15, 145), tx + 300, ry + 8, 15, TEXT_DARK);
        drawText(window, to_string(doc.getFee()), tx + 455, ry + 8, 15, TEXT_DARK);
        drawText(window, to_string(countBookedFor(doc.getId())), tx + 565, ry + 8, 15, TEXT_DARK);
    }
    if (doctors > DOCTOR_ROWS)
        drawText(window, "Scroll for more doctors (" + to_string(doctors) + " in total)",
                 tx + 20, CONTENT_Y + DOCTOR_PANEL_HEIGHT - 22, 12, TEXT_MUTED);

    drawPanel(window, tx, APPOINTMENT_PANEL_Y, RIGHT_PANEL_WIDTH, APPOINTMENT_PANEL_HEIGHT,
              "Appointments (booked first, by time)");
    float aHeader = APPOINTMENT_PANEL_Y + 42;
    drawText(window, "ID", tx + 20, aHeader + 14, 13, TEXT_MUTED, true);
    drawText(window, "TIME", tx + 80, aHeader + 14, 13, TEXT_MUTED, true);
    drawText(window, "PATIENT", tx + 160, aHeader + 14, 13, TEXT_MUTED, true);
    drawText(window, "DOCTOR", tx + 360, aHeader + 14, 13, TEXT_MUTED, true);
    drawText(window, "STATUS", tx + 545, aHeader + 14, 13, TEXT_MUTED, true);

    int order[200];
    int count = sortedAppointments(order, 200);
    if (count == 0)
        drawText(window, "No appointments yet.", tx + 20, APPOINTMENT_PANEL_Y + 88, 15, TEXT_MUTED);
    for (int i = 0; i < APPOINTMENT_ROWS && appointmentScroll + i < count; i++)
    {
        const Appointment& a = department.getAppointment(order[appointmentScroll + i]);
        float ry = APPOINTMENT_PANEL_Y + 80 + i * ROW_HEIGHT;
        drawRowBackground(window, tx + 1, ry, RIGHT_PANEL_WIDTH - 2, i % 2 == 1, a.getId() == selectedAppointmentId);
        drawText(window, "A" + to_string(a.getId()), tx + 20, ry + 8, 15, TEXT_DARK, true);
        drawText(window, a.getSlot().toString(), tx + 80, ry + 8, 15, TEXT_DARK);
        const Patient& p = department.findPatient(a.getPatientId());
        drawText(window, fitText("P" + to_string(p.getId()) + " " + p.getName(), 15, 190), tx + 160, ry + 8, 15, TEXT_DARK);
        const Doctor& doc = department.findDoctor(a.getDoctorId());
        drawText(window, fitText(doc.getName(), 15, 175), tx + 360, ry + 8, 15, TEXT_DARK);
        sf::Color color = ACCENT_COLOR;
        if (a.getStatus() == Appointment::COMPLETED)
            color = SUCCESS_COLOR;
        else if (a.getStatus() == Appointment::CANCELLED)
            color = TEXT_MUTED;
        drawBadge(window, a.getStatusName(), tx + 545, ry + 6, color);
    }
    if (count > APPOINTMENT_ROWS)
    {
        int last = appointmentScroll + APPOINTMENT_ROWS;
        if (last > count)
            last = count;
        drawText(window, "Showing " + to_string(appointmentScroll + 1) + "-" + to_string(last) + " of " +
                 to_string(count) + "   (scroll for more)", tx + 20, CONTENT_Y + 584 - 24, 12, TEXT_MUTED);
    }
}
