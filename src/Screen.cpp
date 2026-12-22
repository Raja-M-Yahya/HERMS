#include "Screen.h"
#include "Theme.h"
using namespace std;

Screen::Screen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s)
    : department(d), font(f), boldFont(b), status(s)
{
}

Screen::~Screen()
{
}

void Screen::drawText(sf::RenderWindow& window, string s, float x, float y,
                      unsigned int size, sf::Color color, bool bold) const
{
    sf::Text text(s, bold ? boldFont : font, size);
    text.setFillColor(color);
    text.setPosition(x, y);
    window.draw(text);
}

void Screen::drawPanel(sf::RenderWindow& window, float x, float y, float width,
                       float height, string title) const
{
    sf::RectangleShape panel(sf::Vector2f(width, height));
    panel.setPosition(x, y);
    panel.setFillColor(PANEL_COLOR);
    panel.setOutlineColor(BORDER_COLOR);
    panel.setOutlineThickness(1);
    window.draw(panel);

    sf::RectangleShape strip(sf::Vector2f(4, 22));
    strip.setPosition(x + 16, y + 16);
    strip.setFillColor(ACCENT_COLOR);
    window.draw(strip);
    drawText(window, title, x + 28, y + 15, 17, TEXT_DARK, true);
}

void Screen::drawRowBackground(sf::RenderWindow& window, float x, float y, float width,
                               bool alternate, bool selected) const
{
    sf::RectangleShape row(sf::Vector2f(width, ROW_HEIGHT));
    row.setPosition(x, y);
    if (selected)
        row.setFillColor(ROW_SELECTED);
    else
        row.setFillColor(alternate ? ROW_ALTERNATE : PANEL_COLOR);
    window.draw(row);
}

void Screen::drawBadge(sf::RenderWindow& window, string s, float x, float y, sf::Color color) const
{
    sf::Text text(s, boldFont, 12);
    float width = text.getLocalBounds().width + 16;
    sf::RectangleShape badge(sf::Vector2f(width, 22));
    badge.setPosition(x, y);
    badge.setFillColor(color);
    window.draw(badge);
    text.setFillColor(sf::Color::White);
    text.setPosition(x + 8, y + 3);
    window.draw(text);
}

string Screen::fitText(string s, unsigned int size, float maxWidth) const
{
    sf::Text text(s, font, size);
    if (text.getLocalBounds().width <= maxWidth)
        return s;
    while (s.length() > 1)
    {
        s.erase(s.length() - 1);
        text.setString(s + "...");
        if (text.getLocalBounds().width <= maxWidth)
            return s + "...";
    }
    return s;
}

int Screen::rowAt(sf::Vector2f mouse, float x, float top, float width, int firstRow,
                  int rowCount, int visibleRows) const
{
    if (mouse.x < x || mouse.x > x + width || mouse.y < top)
        return -1;
    int row = (int)((mouse.y - top) / ROW_HEIGHT);
    if (row >= visibleRows)
        return -1;
    int index = firstRow + row;
    if (index >= rowCount)
        return -1;
    return index;
}

int Screen::scrollBy(int offset, float delta, int rowCount, int visibleRows) const
{
    if (delta > 0)
        offset--;
    else if (delta < 0)
        offset++;
    int maxOffset = rowCount - visibleRows;
    if (maxOffset < 0)
        maxOffset = 0;
    if (offset > maxOffset)
        offset = maxOffset;
    if (offset < 0)
        offset = 0;
    return offset;
}
