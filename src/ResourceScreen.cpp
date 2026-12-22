#include "ResourceScreen.h"
#include "Theme.h"
#include "Validator.h"
#include "Bed.h"
#include "Equipment.h"
using namespace std;

ResourceScreen::ResourceScreen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s)
    : Screen(d, f, b, s)
{
    float x = CONTENT_X + 20;
    bedTypeButton.setup(boldFont, "Bed", x, CONTENT_Y + 68, 142, 36, 14);
    equipmentTypeButton.setup(boldFont, "Equipment", x + 148, CONTENT_Y + 68, 142, 36, 14);
    bedTypeButton.setColors(LIGHT_BUTTON, LIGHT_HOVER, TEXT_DARK);
    equipmentTypeButton.setColors(LIGHT_BUTTON, LIGHT_HOVER, TEXT_DARK);

    newIdBox.setup(font, "New resource ID", "e.g. 104", x, CONTENT_Y + 146, 135, 5, TextBox::NUMBER_INPUT);
    feeBox.setup(font, "Usage fee (Rs)", "e.g. 1500", x + 155, CONTENT_Y + 146, 135, 6, TextBox::NUMBER_INPUT);
    nameBox.setup(font, "Ward", "e.g. Emergency Ward", x, CONTENT_Y + 212, 290, 20, TextBox::TEXT_INPUT);
    addButton.setup(boldFont, "Add resource", x, CONTENT_Y + 262, 290, 42, 15);

    float y = CONTENT_Y + 332;
    resourceBox.setup(font, "Resource ID", "e.g. 101", x, y + 62, 135, 5, TextBox::NUMBER_INPUT);
    patientBox.setup(font, "Patient ID", "e.g. 2", x + 155, y + 62, 135, 6, TextBox::NUMBER_INPUT);
    nextWaitingButton.setup(font, "Use next waiting patient", x, y + 110, 290, 32, 14);
    nextWaitingButton.setColors(LIGHT_BUTTON, LIGHT_HOVER, TEXT_DARK);
    assignButton.setup(boldFont, "Assign", x, y + 154, 142, 42, 15);
    releaseButton.setup(boldFont, "Release", x + 148, y + 154, 142, 42, 15);
    releaseButton.setColors(WARNING_COLOR, WARNING_HOVER, sf::Color::White);

    selectedResourceId = 0;
    scrollOffset = 0;
    selectType(true);
}

string ResourceScreen::getTitle() const
{
    return "Beds and Equipment";
}

void ResourceScreen::selectType(bool bed)
{
    addingBed = bed;
    bedTypeButton.setSelected(bed);
    equipmentTypeButton.setSelected(!bed);
    nameBox.setCaption(bed ? "Ward (type ICU for an ICU bed)" : "Equipment name");
    nameBox.setHint(bed ? "e.g. Emergency Ward" : "e.g. Oxygen Pump");
}

float ResourceScreen::tableTop() const
{
    return CONTENT_Y + 50;
}

int ResourceScreen::visibleRows() const
{
    return (int)((584 - 50 - 30 - 30) / ROW_HEIGHT);
}

void ResourceScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    newIdBox.handleEvent(event, mouse);
    if (!addingBed)
        feeBox.handleEvent(event, mouse);
    nameBox.handleEvent(event, mouse);
    resourceBox.handleEvent(event, mouse);
    patientBox.handleEvent(event, mouse);

    if (event.type == sf::Event::MouseWheelScrolled &&
        mouse.x >= RIGHT_PANEL_X && mouse.x <= RIGHT_PANEL_X + RIGHT_PANEL_WIDTH)
    {
        scrollOffset = scrollBy(scrollOffset, event.mouseWheelScroll.delta,
                                department.getResourceTotal(), visibleRows());
        return;
    }

    if (event.type != sf::Event::MouseButtonPressed || event.mouseButton.button != sf::Mouse::Left)
        return;

    if (bedTypeButton.isClicked(event, mouse))
        selectType(true);
    if (equipmentTypeButton.isClicked(event, mouse))
        selectType(false);

    if (addButton.isClicked(event, mouse))
    {
        int id = Validator::toNumber(newIdBox.getValue(), "Resource ID");
        if (addingBed)
            department.addResource(new Bed(id, nameBox.getValue()));
        else
            department.addResource(new Equipment(id, nameBox.getValue(),
                                                 Validator::toNumber(feeBox.getValue(), "Usage fee")));
        status.showMessage("Added " + string(addingBed ? "bed" : "equipment") + " #" + to_string(id) + ".",
                           StatusBar::SUCCESS);
        newIdBox.clear();
        feeBox.clear();
        nameBox.clear();
    }

    if (nextWaitingButton.isClicked(event, mouse))
    {
        int next = department.nextWaiting();
        if (next == 0)
            status.showMessage("No patient is waiting.", StatusBar::INFO);
        else
        {
            patientBox.setValue(to_string(next));
            status.showMessage("Next waiting patient is P" + to_string(next) + " " +
                               department.findPatient(next).getName() + ".", StatusBar::INFO);
        }
    }

    if (assignButton.isClicked(event, mouse))
    {
        int resourceId = Validator::toNumber(resourceBox.getValue(), "Resource ID");
        int patientId = Validator::toNumber(patientBox.getValue(), "Patient ID");
        department.assign(resourceId, patientId);
        status.showMessage("Resource #" + to_string(resourceId) + " assigned to patient P" +
                           to_string(patientId) + ".", StatusBar::SUCCESS);
        patientBox.clear();
    }

    if (releaseButton.isClicked(event, mouse))
    {
        int resourceId = Validator::toNumber(resourceBox.getValue(), "Resource ID");
        department.release(resourceId);
        status.showMessage("Resource #" + to_string(resourceId) +
                           " released. Its charge was added to the patient's bill.", StatusBar::SUCCESS);
    }

    int row = rowAt(mouse, RIGHT_PANEL_X, tableTop() + 30, RIGHT_PANEL_WIDTH, scrollOffset,
                    department.getResourceTotal(), visibleRows());
    if (row != -1)
    {
        selectedResourceId = department.getResource(row).getId();
        resourceBox.setValue(to_string(selectedResourceId));
    }
}

void ResourceScreen::update(sf::Vector2f mouse)
{
    bedTypeButton.update(mouse);
    equipmentTypeButton.update(mouse);
    addButton.update(mouse);
    nextWaitingButton.update(mouse);
    assignButton.update(mouse);
    releaseButton.update(mouse);
}

void ResourceScreen::draw(sf::RenderWindow& window)
{
    float x = CONTENT_X + 20;
    drawPanel(window, CONTENT_X, CONTENT_Y, LEFT_PANEL_WIDTH, 318, "Add bed or equipment");
    drawText(window, "Type", x, CONTENT_Y + 47, 13, TEXT_MUTED);
    bedTypeButton.draw(window);
    equipmentTypeButton.draw(window);
    newIdBox.draw(window);
    if (addingBed)
    {
        drawText(window, "Charge per use", x + 155, CONTENT_Y + 125, 13, TEXT_MUTED);
        drawText(window, "Rs " + to_string(Bed::GENERAL_CHARGE) + " / ICU " + to_string(Bed::ICU_CHARGE),
                 x + 155, CONTENT_Y + 154, 13, TEXT_DARK);
    }
    else
    {
        feeBox.draw(window);
    }
    nameBox.draw(window);
    addButton.draw(window);

    float y = CONTENT_Y + 332;
    drawPanel(window, CONTENT_X, y, LEFT_PANEL_WIDTH, 252, "Assign or release");
    resourceBox.draw(window);
    patientBox.draw(window);
    nextWaitingButton.draw(window);
    assignButton.draw(window);
    releaseButton.draw(window);
    drawText(window, "Release adds the charge to the bill.", x, y + 212, 13, TEXT_MUTED);

    drawPanel(window, RIGHT_PANEL_X, CONTENT_Y, RIGHT_PANEL_WIDTH, 584, "Beds and equipment");
    float tx = RIGHT_PANEL_X;
    float headerY = tableTop();
    drawText(window, "ID", tx + 20, headerY + 6, 13, TEXT_MUTED, true);
    drawText(window, "TYPE", tx + 95, headerY + 6, 13, TEXT_MUTED, true);
    drawText(window, "DETAILS", tx + 205, headerY + 6, 13, TEXT_MUTED, true);
    drawText(window, "CHARGE (RS)", tx + 380, headerY + 6, 13, TEXT_MUTED, true);
    drawText(window, "USED BY", tx + 500, headerY + 6, 13, TEXT_MUTED, true);

    int total = department.getResourceTotal();
    if (total == 0)
        drawText(window, "No beds or equipment yet. Add one on the left.", tx + 20, headerY + 46, 15, TEXT_MUTED);

    for (int i = 0; i < visibleRows() && scrollOffset + i < total; i++)
    {
        const Resource& r = department.getResource(scrollOffset + i);
        float ry = headerY + 30 + i * ROW_HEIGHT;
        drawRowBackground(window, tx + 1, ry, RIGHT_PANEL_WIDTH - 2, i % 2 == 1, r.getId() == selectedResourceId);
        drawText(window, "#" + to_string(r.getId()), tx + 20, ry + 8, 15, TEXT_DARK, true);
        drawText(window, r.getType(), tx + 95, ry + 8, 15, TEXT_DARK);
        drawText(window, fitText(r.getDetails(), 15, 165), tx + 205, ry + 8, 15, TEXT_DARK);
        drawText(window, to_string(r.getCharge()), tx + 380, ry + 8, 15, TEXT_DARK);
        if (r.isFree())
            drawBadge(window, "Free", tx + 500, ry + 6, SUCCESS_COLOR);
        else
        {
            const Patient& p = department.findPatient(r.getOccupantId());
            drawText(window, fitText("P" + to_string(p.getId()) + " " + p.getName(), 15, 150),
                     tx + 500, ry + 8, 15, ACCENT_COLOR, true);
        }
    }

    if (total > visibleRows())
    {
        int last = scrollOffset + visibleRows();
        if (last > total)
            last = total;
        drawText(window, "Showing " + to_string(scrollOffset + 1) + "-" + to_string(last) + " of " +
                 to_string(total) + "   (scroll for more)", tx + 20, CONTENT_Y + 584 - 24, 12, TEXT_MUTED);
    }
}
