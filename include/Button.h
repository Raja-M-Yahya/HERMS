#ifndef BUTTON_H
#define BUTTON_H

#include <string>
#include <SFML/Graphics.hpp>

class Button
{
private:
    sf::RectangleShape box;
    sf::Text label;
    sf::Color normalColor;
    sf::Color hoverColor;
    sf::Color selectedColor;
    sf::Color textColor;
    bool hovered;
    bool selected;

    void centerLabel();

public:
    Button();

    void setup(const sf::Font& font, std::string text, float x, float y,
               float width, float height, unsigned int size = 15);
    void setColors(sf::Color normal, sf::Color hover, sf::Color text);
    void setSelectedColor(sf::Color color);
    void setText(std::string text);
    void setSelected(bool s);
    bool isSelected() const;

    bool contains(sf::Vector2f point) const;
    void update(sf::Vector2f mouse);
    bool isClicked(const sf::Event& event, sf::Vector2f mouse) const;
    void draw(sf::RenderWindow& window) const;
};

#endif
