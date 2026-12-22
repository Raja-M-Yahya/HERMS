#include "Button.h"
#include "Theme.h"
using namespace std;

Button::Button()
{
    normalColor = ACCENT_COLOR;
    hoverColor = ACCENT_HOVER;
    selectedColor = ACCENT_HOVER;
    textColor = sf::Color::White;
    hovered = false;
    selected = false;
}

void Button::setup(const sf::Font& font, string text, float x, float y,
                   float width, float height, unsigned int size)
{
    box.setPosition(x, y);
    box.setSize(sf::Vector2f(width, height));
    label.setFont(font);
    label.setCharacterSize(size);
    setText(text);
}

void Button::setColors(sf::Color normal, sf::Color hover, sf::Color text)
{
    normalColor = normal;
    hoverColor = hover;
    textColor = text;
}

void Button::setSelectedColor(sf::Color color)
{
    selectedColor = color;
}

void Button::setText(string text)
{
    label.setString(text);
    centerLabel();
}

void Button::centerLabel()
{
    sf::FloatRect bounds = label.getLocalBounds();
    label.setOrigin(bounds.left + bounds.width / 2, bounds.top + bounds.height / 2);
    label.setPosition(box.getPosition().x + box.getSize().x / 2,
                      box.getPosition().y + box.getSize().y / 2);
}

void Button::setSelected(bool s)
{
    selected = s;
}

bool Button::isSelected() const
{
    return selected;
}

bool Button::contains(sf::Vector2f point) const
{
    return box.getGlobalBounds().contains(point);
}

void Button::update(sf::Vector2f mouse)
{
    hovered = contains(mouse);
}

bool Button::isClicked(const sf::Event& event, sf::Vector2f mouse) const
{
    return event.type == sf::Event::MouseButtonPressed &&
           event.mouseButton.button == sf::Mouse::Left && contains(mouse);
}

void Button::draw(sf::RenderWindow& window) const
{
    sf::RectangleShape shape = box;
    sf::Text text = label;
    if (selected)
    {
        shape.setFillColor(selectedColor);
        text.setFillColor(sf::Color::White);
    }
    else
    {
        shape.setFillColor(hovered ? hoverColor : normalColor);
        text.setFillColor(textColor);
    }
    window.draw(shape);
    window.draw(text);
}
