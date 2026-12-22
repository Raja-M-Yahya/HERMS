#ifndef TEXTBOX_H
#define TEXTBOX_H

#include <string>
#include <SFML/Graphics.hpp>

class TextBox
{
private:
    static sf::Clock cursorClock;
    sf::RectangleShape box;
    sf::Text caption;
    sf::Text text;
    sf::Text hint;
    std::string value;
    bool focused;
    int maxLength;
    int mode;

    bool allowed(char c) const;

public:
    enum { TEXT_INPUT = 0, NUMBER_INPUT = 1, TIME_INPUT = 2 };

    TextBox();

    void setup(const sf::Font& font, std::string captionText, std::string hintText,
               float x, float y, float width, int maxLen, int inputMode);
    void setCaption(std::string captionText);
    void setHint(std::string hintText);
    void handleEvent(const sf::Event& event, sf::Vector2f mouse);

    std::string getValue() const;
    void setValue(std::string v);
    void clear();
    bool isFocused() const;
    void draw(sf::RenderWindow& window) const;
};

#endif
