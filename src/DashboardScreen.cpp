#include "DashboardScreen.h"
#include "Theme.h"
using namespace std;

DashboardScreen::DashboardScreen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s)
    : Screen(d, f, b, s)
{
}

string DashboardScreen::getTitle() const
{
    return "Dashboard";
}

void DashboardScreen::handleEvent(const sf::Event&, sf::Vector2f)
{
}

void DashboardScreen::update(sf::Vector2f)
{
}

void DashboardScreen::drawCard(sf::RenderWindow& window, float x, float y, string title,
                               string value, sf::Color color) const
{
    sf::RectangleShape card(sf::Vector2f(240, 104));
    card.setPosition(x, y);
    card.setFillColor(PANEL_COLOR);
    card.setOutlineColor(BORDER_COLOR);
    card.setOutlineThickness(1);
    window.draw(card);

    sf::RectangleShape strip(sf::Vector2f(240, 5));
    strip.setPosition(x, y);
    strip.setFillColor(color);
    window.draw(strip);

    drawText(window, title, x + 18, y + 18, 14, TEXT_MUTED);
    drawText(window, value, x + 18, y + 44, 32, TEXT_DARK, true);
}

int DashboardScreen::sortedWaiting(int order[], int maxCount) const
{
    int count = 0;
    for (int i = 0; i < department.getPatientTotal() && count < maxCount; i++)
    {
        if (department.getPatientStatus(department.getPatient(i).getId()) == "Waiting")
        {
            order[count] = i;
            count++;
        }
    }
    for (int i = 1; i < count; i++)
    {
        int key = order[i];
        int j = i - 1;
        while (j >= 0 && department.getPatient(key) > department.getPatient(order[j]))
        {
            order[j + 1] = order[j];
            j--;
        }
        order[j + 1] = key;
    }
    return count;
}

void DashboardScreen::draw(sf::RenderWindow& window)
{
    float gap = 16.67f;
    int beds = department.countResources("Bed", false);
    int freeBeds = department.countResources("Bed", true);
    int equipment = department.countResources("Equipment", false);
    int freeEquipment = department.countResources("Equipment", true);
    int unpaid = department.getTotalBilled() - department.getTotalPaid();

    drawCard(window, CONTENT_X, CONTENT_Y, "Waiting", to_string(department.countWaiting()), WARNING_COLOR);
    drawCard(window, CONTENT_X + (240 + gap), CONTENT_Y, "In treatment", to_string(department.countInTreatment()), ACCENT_COLOR);
    drawCard(window, CONTENT_X + 2 * (240 + gap), CONTENT_Y, "Discharged", to_string(department.countDischarged()), TEXT_MUTED);
    drawCard(window, CONTENT_X + 3 * (240 + gap), CONTENT_Y, "Doctors", to_string(department.getDoctorTotal()), SIDEBAR_COLOR);

    float y2 = CONTENT_Y + 120;
    drawCard(window, CONTENT_X, y2, "Free beds", to_string(freeBeds) + " / " + to_string(beds), SUCCESS_COLOR);
    drawCard(window, CONTENT_X + (240 + gap), y2, "Free equipment", to_string(freeEquipment) + " / " + to_string(equipment), SUCCESS_COLOR);
    drawCard(window, CONTENT_X + 2 * (240 + gap), y2, "Booked appointments", to_string(department.countBookedAppointments()), ACCENT_COLOR);
    drawCard(window, CONTENT_X + 3 * (240 + gap), y2, "Unpaid bills", "Rs " + to_string(unpaid), DANGER_COLOR);

    float panelY = CONTENT_Y + 240;
    float panelHeight = 584 - 240;
    drawPanel(window, CONTENT_X, panelY, 490, panelHeight, "Next patient to treat");

    int next = department.nextWaiting();
    if (next == 0)
    {
        drawText(window, "No patient is waiting.", CONTENT_X + 28, panelY + 70, 18, TEXT_MUTED);
    }
    else
    {
        const Patient& p = department.findPatient(next);
        drawText(window, "P" + to_string(p.getId()), CONTENT_X + 28, panelY + 64, 16, TEXT_MUTED, true);
        drawText(window, fitText(p.getName(), 30, 430), CONTENT_X + 28, panelY + 88, 30, TEXT_DARK, true);
        drawBadge(window, p.getPriorityName(), CONTENT_X + 28, panelY + 140, priorityColor(p.getPriority()));
        drawText(window, "Bill so far: Rs " + to_string(p.getBill().getTotal()), CONTENT_X + 28, panelY + 180, 15, TEXT_DARK);
    }
    drawText(window, "Rule: highest priority first. On a tie, the patient", CONTENT_X + 28, panelY + panelHeight - 70, 14, TEXT_MUTED);
    drawText(window, "who registered earlier goes first.", CONTENT_X + 28, panelY + panelHeight - 48, 14, TEXT_MUTED);

    float listX = CONTENT_X + 506;
    float listWidth = 504;
    drawPanel(window, listX, panelY, listWidth, panelHeight, "Waiting list");

    int order[100];
    int count = sortedWaiting(order, 100);
    if (count == 0)
        drawText(window, "Nobody is in the waiting list.", listX + 28, panelY + 70, 16, TEXT_MUTED);

    float top = panelY + 58;
    int visible = (int)((panelHeight - 74) / ROW_HEIGHT);
    for (int i = 0; i < count && i < visible; i++)
    {
        const Patient& p = department.getPatient(order[i]);
        float y = top + i * ROW_HEIGHT;
        drawRowBackground(window, listX + 1, y, listWidth - 2, i % 2 == 1, i == 0);
        drawText(window, to_string(i + 1), listX + 20, y + 8, 15, TEXT_MUTED, true);
        drawText(window, "P" + to_string(p.getId()), listX + 52, y + 8, 15, TEXT_DARK, true);
        drawText(window, fitText(p.getName(), 15, 250), listX + 110, y + 8, 15, TEXT_DARK);
        drawBadge(window, p.getPriorityName(), listX + 390, y + 6, priorityColor(p.getPriority()));
    }
    if (count > visible)
        drawText(window, "+ " + to_string(count - visible) + " more", listX + 20, top + visible * ROW_HEIGHT + 2, 13, TEXT_MUTED);
}
