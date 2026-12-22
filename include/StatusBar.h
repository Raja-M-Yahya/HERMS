#ifndef STATUSBAR_H
#define STATUSBAR_H

#include <string>
#include <SFML/Graphics.hpp>
#include "HospitalException.h"

class StatusBar
{
private:
    const sf::Font* font;
    std::string message;
    int type;

public:
    enum { INFO = 0, SUCCESS = 1, ERROR_MESSAGE = 2 };

    StatusBar();

    void setFont(const sf::Font& f);
    void showMessage(std::string m, int t);
    void showError(const HospitalException& e);
    std::string getMessage() const;
    int getType() const;
    void draw(sf::RenderWindow& window, float x, float y, float width, float height) const;
};

#endif
