#include <fstream>
#include <iostream>
#include "HospitalApp.h"
#include "HospitalException.h"
#include "Theme.h"
#include "Bed.h"
#include "Equipment.h"
#include "DashboardScreen.h"
#include "PatientScreen.h"
#include "ResourceScreen.h"
#include "DoctorScreen.h"
#include "BillingScreen.h"
using namespace std;

HospitalApp::HospitalApp()
{
    for (int i = 0; i < SCREEN_COUNT; i++)
        screens[i] = NULL;
    currentScreen = 0;
    dataFile = "hospital_data.txt";
    safeToSave = true;

    loadFonts();
    status.setFont(font);

    screens[0] = new DashboardScreen(department, font, boldFont, status);
    screens[1] = new PatientScreen(department, font, boldFont, status);
    screens[2] = new ResourceScreen(department, font, boldFont, status);
    screens[3] = new DoctorScreen(department, font, boldFont, status);
    screens[4] = new BillingScreen(department, font, boldFont, status);

    string names[SCREEN_COUNT] = { "Dashboard", "Patients", "Beds & Equipment", "Doctors", "Billing" };
    for (int i = 0; i < SCREEN_COUNT; i++)
    {
        navButtons[i].setup(boldFont, names[i], 15, 112 + i * 54, 200, 44, 15);
        navButtons[i].setColors(SIDEBAR_COLOR, SIDEBAR_HOVER, sf::Color(200, 212, 224));
        navButtons[i].setSelectedColor(ACCENT_COLOR);
    }
    saveButton.setup(boldFont, "Save", 15, 600, 97, 40, 15);
    loadButton.setup(boldFont, "Load", 118, 600, 97, 40, 15);
    loadButton.setColors(SIDEBAR_HOVER, sf::Color(60, 88, 120), sf::Color::White);
    selectScreen(0);

    startData();

    window.create(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
                  "Hospital Emergency and Resource Management",
                  sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
}

HospitalApp::~HospitalApp()
{
    for (int i = 0; i < SCREEN_COUNT; i++)
        delete screens[i];
}

string HospitalApp::findAsset(string fileName) const
{
    string folders[4] = { "assets/", "../assets/", "../../assets/", "../../../assets/" };
    for (int i = 0; i < 4; i++)
    {
        ifstream test((folders[i] + fileName).c_str());
        if (test)
            return folders[i] + fileName;
    }
    return "";
}

void HospitalApp::loadFonts()
{
    string regular = findAsset("fonts/DejaVuSans.ttf");
    string bold = findAsset("fonts/DejaVuSans-Bold.ttf");
    if (regular == "" || !font.loadFromFile(regular))
    {
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf"))
            throw HospitalException(HospitalException::FILE_ERROR,
                                    "Font not found. Keep the assets folder next to the program.");
    }
    if (bold == "" || !boldFont.loadFromFile(bold))
    {
        if (!boldFont.loadFromFile("C:/Windows/Fonts/arialbd.ttf"))
            boldFont = font;
    }
}

void HospitalApp::addDemoData()
{
    department.addResource(new Bed(101, "Emergency Ward"));
    department.addResource(new Bed(102, "Emergency Ward"));
    department.addResource(new Bed(103, "ICU"));
    department.addResource(new Equipment(201, "Ventilator", 2000));
    department.addResource(new Equipment(202, "ECG Monitor", 1000));
    department.addResource(new Equipment(203, "Wheelchair", 300));
    department.addDoctor("Dr. Sana Malik", "Emergency", 1500);
    department.addDoctor("Dr. Bilal Ahmed", "Cardiology", 2500);
    department.addDoctor("Dr. Hina Shah", "Orthopedics", 2000);
}

void HospitalApp::startData()
{
    ifstream test(dataFile.c_str());
    if (!test)
    {
        addDemoData();
        status.showMessage("Welcome. Demo beds, equipment and doctors are ready. Register a patient to begin.",
                           StatusBar::INFO);
        return;
    }
    test.close();
    try
    {
        department.loadData(dataFile);
        status.showMessage("Loaded saved data from " + dataFile + ".", StatusBar::SUCCESS);
    }
    catch (HospitalException& e)
    {
        addDemoData();
        safeToSave = false;
        status.showMessage("Could not load " + dataFile + ". Demo data shown; press Save to replace the file.",
                           StatusBar::ERROR_MESSAGE);
        cout << "Error " << e.getCode() << ": " << e.getMessage() << "\n";
    }
}

void HospitalApp::saveData()
{
    department.saveData(dataFile);
    safeToSave = true;
    status.showMessage("All data saved to " + dataFile + ".", StatusBar::SUCCESS);
}

void HospitalApp::loadData()
{
    department.loadData(dataFile);
    safeToSave = true;
    status.showMessage("Data loaded from " + dataFile + ".", StatusBar::SUCCESS);
}

void HospitalApp::selectScreen(int index)
{
    if (index != currentScreen && status.getType() == StatusBar::ERROR_MESSAGE)
        status.showMessage("Ready.", StatusBar::INFO);
    currentScreen = index;
    for (int i = 0; i < SCREEN_COUNT; i++)
        navButtons[i].setSelected(i == index);
}

void HospitalApp::handleEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            if (safeToSave)
            {
                try
                {
                    department.saveData(dataFile);
                }
                catch (HospitalException& e)
                {
                    cout << "Error " << e.getCode() << ": " << e.getMessage() << "\n";
                }
            }
            window.close();
            return;
        }

        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        if (event.type == sf::Event::MouseButtonPressed)
            mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        else if (event.type == sf::Event::MouseWheelScrolled)
            mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseWheelScroll.x, event.mouseWheelScroll.y));

        try
        {
            for (int i = 0; i < SCREEN_COUNT; i++)
            {
                if (navButtons[i].isClicked(event, mouse))
                    selectScreen(i);
            }
            if (saveButton.isClicked(event, mouse))
                saveData();
            if (loadButton.isClicked(event, mouse))
                loadData();
            if (event.type == sf::Event::KeyPressed && event.key.control && event.key.code == sf::Keyboard::S)
                saveData();

            screens[currentScreen]->handleEvent(event, mouse);
        }
        catch (HospitalException& e)
        {
            status.showError(e);
        }
    }
}

void HospitalApp::drawSidebar()
{
    sf::RectangleShape sidebar(sf::Vector2f(SIDEBAR_WIDTH, WINDOW_HEIGHT));
    sidebar.setFillColor(SIDEBAR_COLOR);
    window.draw(sidebar);

    sf::Text title("HERMS", boldFont, 28);
    title.setFillColor(sf::Color::White);
    title.setPosition(24, 22);
    window.draw(title);

    sf::Text subtitle("Hospital Emergency and\nResource Management", font, 13);
    subtitle.setFillColor(sf::Color(170, 186, 204));
    subtitle.setPosition(24, 58);
    window.draw(subtitle);

    for (int i = 0; i < SCREEN_COUNT; i++)
        navButtons[i].draw(window);

    sf::Text dataLabel("Data file: " + dataFile, font, 12);
    dataLabel.setFillColor(sf::Color(170, 186, 204));
    dataLabel.setPosition(16, 576);
    window.draw(dataLabel);
    saveButton.draw(window);
    loadButton.draw(window);

    sf::Text note("Classroom simulation only", font, 12);
    note.setFillColor(sf::Color(130, 150, 172));
    note.setPosition(16, 656);
    window.draw(note);
}

void HospitalApp::drawHeader()
{
    sf::RectangleShape header(sf::Vector2f(WINDOW_WIDTH - SIDEBAR_WIDTH, HEADER_HEIGHT));
    header.setPosition(SIDEBAR_WIDTH, 0);
    header.setFillColor(PANEL_COLOR);
    header.setOutlineColor(BORDER_COLOR);
    header.setOutlineThickness(1);
    window.draw(header);

    sf::Text title(screens[currentScreen]->getTitle(), boldFont, 24);
    title.setFillColor(TEXT_DARK);
    title.setPosition(CONTENT_X, 16);
    window.draw(title);

    int next = department.nextWaiting();
    string label = "No patient waiting";
    sf::Color color = TEXT_MUTED;
    if (next != 0)
    {
        const Patient& p = department.findPatient(next);
        label = "Next: P" + to_string(next) + " " + p.getName() + " (" + p.getPriorityName() + ")";
        color = priorityColor(p.getPriority());
    }
    sf::Text chip(label, boldFont, 14);
    float width = chip.getLocalBounds().width + 28;
    sf::RectangleShape box(sf::Vector2f(width, 34));
    box.setPosition(WINDOW_WIDTH - 20 - width, 15);
    box.setFillColor(color);
    window.draw(box);
    chip.setFillColor(sf::Color::White);
    chip.setPosition(WINDOW_WIDTH - 20 - width + 14, 22);
    window.draw(chip);
}

void HospitalApp::drawFrame()
{
    window.clear(BACKGROUND_COLOR);
    try
    {
        screens[currentScreen]->draw(window);
        drawHeader();
    }
    catch (HospitalException& e)
    {
        status.showError(e);
    }
    drawSidebar();
    status.draw(window, SIDEBAR_WIDTH, WINDOW_HEIGHT - STATUS_HEIGHT, WINDOW_WIDTH - SIDEBAR_WIDTH, STATUS_HEIGHT);
    window.display();
}

void HospitalApp::run()
{
    while (window.isOpen())
    {
        handleEvents();
        if (!window.isOpen())
            break;
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        for (int i = 0; i < SCREEN_COUNT; i++)
            navButtons[i].update(mouse);
        saveButton.update(mouse);
        loadButton.update(mouse);
        screens[currentScreen]->update(mouse);
        drawFrame();
    }
}
