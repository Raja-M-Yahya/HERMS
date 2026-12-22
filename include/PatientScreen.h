#ifndef PATIENTSCREEN_H
#define PATIENTSCREEN_H

#include "Screen.h"
#include "Button.h"
#include "TextBox.h"

class PatientScreen : public Screen
{
private:
    TextBox nameBox;
    Button priorityButtons[3];
    Button registerButton;
    TextBox dischargeBox;
    Button dischargeButton;
    int selectedPriority;
    int selectedPatientId;
    int scrollOffset;

    void selectPriority(int p);
    int visibleRows() const;
    float tableTop() const;

public:
    PatientScreen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s);

    std::string getTitle() const;
    void handleEvent(const sf::Event& event, sf::Vector2f mouse);
    void update(sf::Vector2f mouse);
    void draw(sf::RenderWindow& window);
};

#endif
