#ifndef BILLINGSCREEN_H
#define BILLINGSCREEN_H

#include "Screen.h"
#include "Button.h"
#include "TextBox.h"

class BillingScreen : public Screen
{
private:
    TextBox patientBox;
    Button showButton;
    Button payButton;
    Button saveButton;
    int selectedPatientId;
    int itemScroll;

    int unpaidList(int order[], int maxCount) const;
    void selectPatient(int patientId);

public:
    BillingScreen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s);

    std::string getTitle() const;
    void handleEvent(const sf::Event& event, sf::Vector2f mouse);
    void update(sf::Vector2f mouse);
    void draw(sf::RenderWindow& window);
};

#endif
