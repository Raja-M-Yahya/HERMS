#include "StatusBar.h"
#include "Theme.h"
using namespace std;

StatusBar::StatusBar()
{
    font = NULL;
    message = "Ready.";
    type = INFO;
}

void StatusBar::setFont(const sf::Font& f)
{
    font = &f;
}

void StatusBar::showMessage(string m, int t)
{
    message = m;
    type = t;
}

void StatusBar::showError(const HospitalException& e)
{
    showMessage("Error " + to_string(e.getCode()) + ": " + e.getMessage(), ERROR_MESSAGE);
}

string StatusBar::getMessage() const
{
    return message;
}

int StatusBar::getType() const
{
    return type;
}

void StatusBar::draw(sf::RenderWindow& window, float x, float y, float width, float height) const
{
    sf::Color color = SIDEBAR_COLOR;
    if (type == SUCCESS)
        color = SUCCESS_COLOR;
    else if (type == ERROR_MESSAGE)
        color = DANGER_COLOR;

    sf::RectangleShape bar(sf::Vector2f(width, height));
    bar.setPosition(x, y);
    bar.setFillColor(color);
    window.draw(bar);

    if (font != NULL)
    {
        sf::Text text(message, *font, 15);
        text.setFillColor(sf::Color::White);
        text.setPosition(x + 20, y + (height - 20) / 2);
        window.draw(text);
    }
}
