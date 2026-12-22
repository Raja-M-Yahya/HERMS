#ifndef RESOURCESCREEN_H
#define RESOURCESCREEN_H

#include "Screen.h"
#include "Button.h"
#include "TextBox.h"

class ResourceScreen : public Screen
{
private:
    Button bedTypeButton;
    Button equipmentTypeButton;
    TextBox newIdBox;
    TextBox feeBox;
    TextBox nameBox;
    Button addButton;
    TextBox resourceBox;
    TextBox patientBox;
    Button nextWaitingButton;
    Button assignButton;
    Button releaseButton;
    bool addingBed;
    int selectedResourceId;
    int scrollOffset;

    void selectType(bool bed);
    int visibleRows() const;
    float tableTop() const;

public:
    ResourceScreen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s);

    std::string getTitle() const;
    void handleEvent(const sf::Event& event, sf::Vector2f mouse);
    void update(sf::Vector2f mouse);
    void draw(sf::RenderWindow& window);
};

#endif
