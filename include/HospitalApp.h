#ifndef HOSPITALAPP_H
#define HOSPITALAPP_H

#include <string>
#include <SFML/Graphics.hpp>
#include "EmergencyDepartment.h"
#include "StatusBar.h"
#include "Screen.h"
#include "Button.h"

class HospitalApp
{
private:
    enum { SCREEN_COUNT = 5 };

    sf::RenderWindow window;
    sf::Font font;
    sf::Font boldFont;
    EmergencyDepartment department;
    StatusBar status;
    Screen* screens[SCREEN_COUNT];
    Button navButtons[SCREEN_COUNT];
    Button saveButton;
    Button loadButton;
    int currentScreen;
    std::string dataFile;
    bool safeToSave;

    std::string findAsset(std::string fileName) const;
    void loadFonts();
    void addDemoData();
    void startData();
    void saveData();
    void loadData();
    void selectScreen(int index);
    void handleEvents();
    void drawSidebar();
    void drawHeader();
    void drawFrame();

public:
    HospitalApp();
    ~HospitalApp();
    HospitalApp(const HospitalApp&) = delete;
    HospitalApp& operator=(const HospitalApp&) = delete;

    void run();
};

#endif
