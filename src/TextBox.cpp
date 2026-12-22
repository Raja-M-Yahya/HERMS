#include "TextBox.h"
#include "Theme.h"
using namespace std;

sf::Clock TextBox::cursorClock;

TextBox::TextBox()
{
    value = "";
    focused = false;
    maxLength = 20;
    mode = TEXT_INPUT;
}

void TextBox::setup(const sf::Font& font, string captionText, string hintText,
                    float x, float y, float width, int maxLen, int inputMode)
{
    box.setPosition(x, y);
    box.setSize(sf::Vector2f(width, 36));
    box.setOutlineThickness(1);

    caption.setFont(font);
    caption.setCharacterSize(13);
    caption.setFillColor(TEXT_MUTED);
    caption.setPosition(x, y - 21);
    caption.setString(captionText);

    text.setFont(font);
    text.setCharacterSize(15);
    text.setFillColor(TEXT_DARK);
    text.setPosition(x + 10, y + 8);

    hint = text;
    hint.setFillColor(sf::Color(160, 172, 186));
    hint.setString(hintText);

    maxLength = maxLen;
    mode = inputMode;
}

void TextBox::setCaption(string captionText)
{
    caption.setString(captionText);
}

void TextBox::setHint(string hintText)
{
    hint.setString(hintText);
}

bool TextBox::allowed(char c) const
{
    if (mode == NUMBER_INPUT)
        return c >= '0' && c <= '9';
    if (mode == TIME_INPUT)
        return (c >= '0' && c <= '9') || c == ':';
    return c >= 32 && c <= 126 && c != '|';
}

void TextBox::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        focused = box.getGlobalBounds().contains(mouse);
        cursorClock.restart();
    }
    else if (event.type == sf::Event::TextEntered && focused)
    {
        sf::Uint32 code = event.text.unicode;
        if (code == 8)
        {
            if (!value.empty())
                value.erase(value.length() - 1);
        }
        else if (code < 128 && allowed((char)code) && (int)value.length() < maxLength)
        {
            value += (char)code;
        }
        cursorClock.restart();
    }
}

string TextBox::getValue() const
{
    return value;
}

void TextBox::setValue(string v)
{
    if ((int)v.length() > maxLength)
        v = v.substr(0, maxLength);
    value = v;
}

void TextBox::clear()
{
    value = "";
}

bool TextBox::isFocused() const
{
    return focused;
}

void TextBox::draw(sf::RenderWindow& window) const
{
    sf::RectangleShape shape = box;
    shape.setFillColor(sf::Color::White);
    shape.setOutlineColor(focused ? ACCENT_COLOR : BORDER_COLOR);
    shape.setOutlineThickness(focused ? 2.f : 1.f);
    window.draw(caption);
    window.draw(shape);

    float maxWidth = box.getSize().x - 22;
    sf::Text shown = text;
    string visible = value;
    shown.setString(visible);
    while (!visible.empty() && shown.getLocalBounds().width > maxWidth)
    {
        visible.erase(0, 1);
        shown.setString(visible);
    }

    if (value.empty() && !focused)
        window.draw(hint);
    else
        window.draw(shown);

    if (focused && cursorClock.getElapsedTime().asMilliseconds() % 1000 < 550)
    {
        float cursorX = shown.findCharacterPos(visible.length()).x + 1;
        sf::RectangleShape cursor(sf::Vector2f(2, 20));
        cursor.setPosition(cursorX, box.getPosition().y + 8);
        cursor.setFillColor(ACCENT_COLOR);
        window.draw(cursor);
    }
}
