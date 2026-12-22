#ifndef THEME_H
#define THEME_H

#include <SFML/Graphics.hpp>

const unsigned int WINDOW_WIDTH = 1280;
const unsigned int WINDOW_HEIGHT = 720;
const float SIDEBAR_WIDTH = 230;
const float HEADER_HEIGHT = 64;
const float STATUS_HEIGHT = 40;
const float CONTENT_X = 250;
const float CONTENT_Y = 84;
const float LEFT_PANEL_WIDTH = 330;
const float RIGHT_PANEL_X = 596;
const float RIGHT_PANEL_WIDTH = 664;
const float ROW_HEIGHT = 34;

const sf::Color SIDEBAR_COLOR(27, 46, 69);
const sf::Color SIDEBAR_HOVER(43, 66, 94);
const sf::Color BACKGROUND_COLOR(238, 243, 247);
const sf::Color PANEL_COLOR(255, 255, 255);
const sf::Color BORDER_COLOR(214, 224, 232);
const sf::Color TEXT_DARK(27, 46, 69);
const sf::Color TEXT_MUTED(104, 118, 136);
const sf::Color ACCENT_COLOR(15, 124, 128);
const sf::Color ACCENT_HOVER(11, 98, 102);
const sf::Color DANGER_COLOR(196, 62, 62);
const sf::Color DANGER_HOVER(160, 45, 45);
const sf::Color WARNING_COLOR(222, 145, 40);
const sf::Color WARNING_HOVER(190, 120, 25);
const sf::Color SUCCESS_COLOR(46, 150, 100);
const sf::Color SUCCESS_HOVER(34, 120, 80);
const sf::Color LIGHT_BUTTON(228, 235, 241);
const sf::Color LIGHT_HOVER(210, 221, 230);
const sf::Color ROW_ALTERNATE(246, 249, 251);
const sf::Color ROW_SELECTED(216, 238, 238);

inline sf::Color priorityColor(int priority)
{
    if (priority == 3)
        return DANGER_COLOR;
    if (priority == 2)
        return WARNING_COLOR;
    return SUCCESS_COLOR;
}

#endif
