#ifndef SCREEN_H
#define SCREEN_H

#include <string>
#include <SFML/Graphics.hpp>
#include "EmergencyDepartment.h"
#include "StatusBar.h"

class Screen
{
protected:
    EmergencyDepartment& department;
    const sf::Font& font;
    const sf::Font& boldFont;
    StatusBar& status;

    void drawText(sf::RenderWindow& window, std::string s, float x, float y,
                  unsigned int size, sf::Color color, bool bold = false) const;
    void drawPanel(sf::RenderWindow& window, float x, float y, float width,
                   float height, std::string title) const;
    void drawRowBackground(sf::RenderWindow& window, float x, float y, float width,
                           bool alternate, bool selected) const;
    void drawBadge(sf::RenderWindow& window, std::string s, float x, float y, sf::Color color) const;
    std::string fitText(std::string s, unsigned int size, float maxWidth) const;
    int rowAt(sf::Vector2f mouse, float x, float top, float width, int firstRow,
              int rowCount, int visibleRows) const;
    int scrollBy(int offset, float delta, int rowCount, int visibleRows) const;

public:
    Screen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s);
    virtual ~Screen();

    virtual std::string getTitle() const = 0;
    virtual void handleEvent(const sf::Event& event, sf::Vector2f mouse) = 0;
    virtual void update(sf::Vector2f mouse) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;
};

#endif
