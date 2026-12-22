#ifndef DOCTORSCREEN_H
#define DOCTORSCREEN_H

#include "Screen.h"
#include "Button.h"
#include "TextBox.h"

class DoctorScreen : public Screen
{
private:
    TextBox nameBox;
    TextBox specialtyBox;
    TextBox feeBox;
    Button addButton;
    TextBox patientBox;
    TextBox doctorBox;
    TextBox timeBox;
    Button bookButton;
    TextBox appointmentBox;
    Button completeButton;
    Button cancelButton;
    int selectedDoctorId;
    int selectedAppointmentId;
    int doctorScroll;
    int appointmentScroll;

    bool comesBefore(const Appointment& a, const Appointment& b) const;
    int sortedAppointments(int order[], int maxCount) const;
    int countBookedFor(int doctorId) const;

public:
    DoctorScreen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s);

    std::string getTitle() const;
    void handleEvent(const sf::Event& event, sf::Vector2f mouse);
    void update(sf::Vector2f mouse);
    void draw(sf::RenderWindow& window);
};

#endif
