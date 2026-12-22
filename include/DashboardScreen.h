#ifndef DASHBOARDSCREEN_H
#define DASHBOARDSCREEN_H

#include "Screen.h"

class DashboardScreen : public Screen
{
private:
    void drawCard(sf::RenderWindow& window, float x, float y, std::string title,
                  std::string value, sf::Color color) const;
    int sortedWaiting(int order[], int maxCount) const;

public:
    DashboardScreen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s);

    std::string getTitle() const;
    void handleEvent(const sf::Event& event, sf::Vector2f mouse);
    void update(sf::Vector2f mouse);
    void draw(sf::RenderWindow& window);
};

#endif
