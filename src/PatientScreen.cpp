#include "PatientScreen.h"
#include "Theme.h"
#include "Validator.h"
using namespace std;

PatientScreen::PatientScreen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s)
    : Screen(d, f, b, s)
{
    float x = CONTENT_X + 20;
    nameBox.setup(font, "Patient name (use a fictional name)", "e.g. Demo-A", x, CONTENT_Y + 82, 290, 24, TextBox::TEXT_INPUT);

    string names[3] = { "Routine", "Urgent", "Critical" };
    for (int i = 0; i < 3; i++)
    {
        priorityButtons[i].setup(boldFont, names[i], x + i * 99, CONTENT_Y + 154, 92, 36, 14);
        priorityButtons[i].setColors(LIGHT_BUTTON, LIGHT_HOVER, TEXT_DARK);
        priorityButtons[i].setSelectedColor(priorityColor(i + 1));
    }
    registerButton.setup(boldFont, "Register patient", x, CONTENT_Y + 212, 290, 42, 15);

    dischargeBox.setup(font, "Patient ID (or click a row)", "e.g. 2", x, CONTENT_Y + 368, 290, 6, TextBox::NUMBER_INPUT);
    dischargeButton.setup(boldFont, "Discharge patient", x, CONTENT_Y + 418, 290, 42, 15);
    dischargeButton.setColors(DANGER_COLOR, DANGER_HOVER, sf::Color::White);

    selectedPatientId = 0;
    scrollOffset = 0;
    selectPriority(1);
}

string PatientScreen::getTitle() const
{
    return "Patients";
}

void PatientScreen::selectPriority(int p)
{
    selectedPriority = p;
    for (int i = 0; i < 3; i++)
        priorityButtons[i].setSelected(i + 1 == p);
}

float PatientScreen::tableTop() const
{
    return CONTENT_Y + 50;
}

int PatientScreen::visibleRows() const
{
    return (int)((584 - 50 - 30 - 30) / ROW_HEIGHT);
}

void PatientScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    nameBox.handleEvent(event, mouse);
    dischargeBox.handleEvent(event, mouse);

    if (event.type == sf::Event::MouseWheelScrolled &&
        mouse.x >= RIGHT_PANEL_X && mouse.x <= RIGHT_PANEL_X + RIGHT_PANEL_WIDTH)
    {
        scrollOffset = scrollBy(scrollOffset, event.mouseWheelScroll.delta,
                                department.getPatientTotal(), visibleRows());
        return;
    }

    if (event.type != sf::Event::MouseButtonPressed || event.mouseButton.button != sf::Mouse::Left)
        return;

    for (int i = 0; i < 3; i++)
    {
        if (priorityButtons[i].isClicked(event, mouse))
            selectPriority(i + 1);
    }

    if (registerButton.isClicked(event, mouse))
    {
        int id = department.registerPatient(nameBox.getValue(), selectedPriority);
        status.showMessage("Registered patient P" + to_string(id) + " (" +
                           department.findPatient(id).getPriorityName() + "). Registration fee Rs " +
                           to_string(Patient::REGISTRATION_FEE) + " added to the bill.", StatusBar::SUCCESS);
        nameBox.clear();
        selectPriority(1);
        int total = department.getPatientTotal();
        if (total > visibleRows())
            scrollOffset = total - visibleRows();
    }

    if (dischargeButton.isClicked(event, mouse))
    {
        int id = Validator::toNumber(dischargeBox.getValue(), "Patient ID");
        department.dischargePatient(id);
        status.showMessage("Patient P" + to_string(id) + " discharged. Resources released and bill now Rs " +
                           to_string(department.findPatient(id).getBill().getTotal()) + ".", StatusBar::SUCCESS);
        dischargeBox.clear();
        selectedPatientId = 0;
    }

    int row = rowAt(mouse, RIGHT_PANEL_X, tableTop() + 30, RIGHT_PANEL_WIDTH, scrollOffset,
                    department.getPatientTotal(), visibleRows());
    if (row != -1)
    {
        selectedPatientId = department.getPatient(row).getId();
        dischargeBox.setValue(to_string(selectedPatientId));
    }
}

void PatientScreen::update(sf::Vector2f mouse)
{
    for (int i = 0; i < 3; i++)
        priorityButtons[i].update(mouse);
    registerButton.update(mouse);
    dischargeButton.update(mouse);
}

void PatientScreen::draw(sf::RenderWindow& window)
{
    drawPanel(window, CONTENT_X, CONTENT_Y, LEFT_PANEL_WIDTH, 270, "Register patient");
    nameBox.draw(window);
    drawText(window, "Priority", CONTENT_X + 20, CONTENT_Y + 131, 13, TEXT_MUTED);
    for (int i = 0; i < 3; i++)
        priorityButtons[i].draw(window);
    registerButton.draw(window);

    drawPanel(window, CONTENT_X, CONTENT_Y + 286, LEFT_PANEL_WIDTH, 190, "Discharge patient");
    dischargeBox.draw(window);
    dischargeButton.draw(window);

    float infoY = CONTENT_Y + 492;
    drawPanel(window, CONTENT_X, infoY, LEFT_PANEL_WIDTH, 92, "Good to know");
    drawText(window, "Discharge frees every bed and machine the", CONTENT_X + 20, infoY + 46, 13, TEXT_MUTED);
    drawText(window, "patient holds and adds their charges.", CONTENT_X + 20, infoY + 66, 13, TEXT_MUTED);

    drawPanel(window, RIGHT_PANEL_X, CONTENT_Y, RIGHT_PANEL_WIDTH, 584, "All patients");
    float x = RIGHT_PANEL_X;
    float headerY = tableTop();
    drawText(window, "ID", x + 20, headerY + 6, 13, TEXT_MUTED, true);
    drawText(window, "NAME", x + 80, headerY + 6, 13, TEXT_MUTED, true);
    drawText(window, "PRIORITY", x + 300, headerY + 6, 13, TEXT_MUTED, true);
    drawText(window, "STATUS", x + 410, headerY + 6, 13, TEXT_MUTED, true);
    drawText(window, "BILL (RS)", x + 545, headerY + 6, 13, TEXT_MUTED, true);

    int total = department.getPatientTotal();
    if (total == 0)
        drawText(window, "No patients yet. Register one on the left.", x + 20, headerY + 46, 15, TEXT_MUTED);

    for (int i = 0; i < visibleRows() && scrollOffset + i < total; i++)
    {
        const Patient& p = department.getPatient(scrollOffset + i);
        float y = headerY + 30 + i * ROW_HEIGHT;
        string state = department.getPatientStatus(p.getId());
        sf::Color stateColor = TEXT_DARK;
        if (state == "Waiting")
            stateColor = WARNING_HOVER;
        else if (state == "In treatment")
            stateColor = ACCENT_COLOR;
        else
            stateColor = TEXT_MUTED;

        drawRowBackground(window, x + 1, y, RIGHT_PANEL_WIDTH - 2, i % 2 == 1, p.getId() == selectedPatientId);
        drawText(window, "P" + to_string(p.getId()), x + 20, y + 8, 15, TEXT_DARK, true);
        drawText(window, fitText(p.getName(), 15, 205), x + 80, y + 8, 15, TEXT_DARK);
        drawBadge(window, p.getPriorityName(), x + 300, y + 6, priorityColor(p.getPriority()));
        drawText(window, state, x + 410, y + 8, 15, stateColor);
        string bill = to_string(p.getBill().getTotal()) + (p.getBill().isPaid() ? "  paid" : "");
        drawText(window, bill, x + 545, y + 8, 15, p.getBill().isPaid() ? SUCCESS_COLOR : TEXT_DARK);
    }

    if (total > visibleRows())
    {
        int last = scrollOffset + visibleRows();
        if (last > total)
            last = total;
        drawText(window, "Showing " + to_string(scrollOffset + 1) + "-" + to_string(last) + " of " +
                 to_string(total) + "   (scroll for more)", x + 20, CONTENT_Y + 584 - 24, 12, TEXT_MUTED);
    }
}
