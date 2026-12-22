#include "BillingScreen.h"
#include "Theme.h"
#include "Validator.h"
using namespace std;

const float TOTALS_PANEL_Y = CONTENT_Y + 268;
const float UNPAID_TOP = TOTALS_PANEL_Y + 160;
const int UNPAID_ROWS = 4;
const int ITEM_ROWS = 10;

BillingScreen::BillingScreen(EmergencyDepartment& d, const sf::Font& f, const sf::Font& b, StatusBar& s)
    : Screen(d, f, b, s)
{
    float x = CONTENT_X + 20;
    patientBox.setup(font, "Patient ID", "e.g. 2", x, CONTENT_Y + 82, 290, 6, TextBox::NUMBER_INPUT);
    showButton.setup(boldFont, "Show bill", x, CONTENT_Y + 130, 290, 42, 15);
    payButton.setup(boldFont, "Mark as paid", x, CONTENT_Y + 182, 142, 42, 15);
    payButton.setColors(SUCCESS_COLOR, SUCCESS_HOVER, sf::Color::White);
    saveButton.setup(boldFont, "Save to file", x + 148, CONTENT_Y + 182, 142, 42, 15);
    saveButton.setColors(SIDEBAR_COLOR, SIDEBAR_HOVER, sf::Color::White);
    selectedPatientId = 0;
    itemScroll = 0;
}

string BillingScreen::getTitle() const
{
    return "Billing";
}

int BillingScreen::unpaidList(int order[], int maxCount) const
{
    int count = 0;
    for (int i = 0; i < department.getPatientTotal() && count < maxCount; i++)
    {
        const Bill& bill = department.getPatient(i).getBill();
        if (!bill.isPaid() && bill.getTotal() > 0)
        {
            order[count] = i;
            count++;
        }
    }
    return count;
}

void BillingScreen::selectPatient(int patientId)
{
    department.findPatient(patientId);
    selectedPatientId = patientId;
    itemScroll = 0;
    patientBox.setValue(to_string(patientId));
}

void BillingScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    patientBox.handleEvent(event, mouse);

    if (event.type == sf::Event::MouseWheelScrolled && mouse.x >= RIGHT_PANEL_X && selectedPatientId != 0)
    {
        itemScroll = scrollBy(itemScroll, event.mouseWheelScroll.delta,
                              department.findPatient(selectedPatientId).getBill().getItemCount(), ITEM_ROWS);
        return;
    }

    if (event.type != sf::Event::MouseButtonPressed || event.mouseButton.button != sf::Mouse::Left)
        return;

    if (showButton.isClicked(event, mouse))
    {
        selectPatient(Validator::toNumber(patientBox.getValue(), "Patient ID"));
        status.showMessage("Showing the bill of patient P" + to_string(selectedPatientId) + ".", StatusBar::INFO);
    }

    if (payButton.isClicked(event, mouse))
    {
        int id = Validator::toNumber(patientBox.getValue(), "Patient ID");
        department.payBill(id);
        selectPatient(id);
        status.showMessage("Bill of patient P" + to_string(id) + " marked as paid (Rs " +
                           to_string(department.findPatient(id).getBill().getTotal()) + ").", StatusBar::SUCCESS);
    }

    if (saveButton.isClicked(event, mouse))
    {
        int id = Validator::toNumber(patientBox.getValue(), "Patient ID");
        string fileName = "bill_P" + to_string(id) + ".txt";
        department.saveBill(id, fileName);
        selectPatient(id);
        status.showMessage("Bill saved to " + fileName + ".", StatusBar::SUCCESS);
    }

    int order[100];
    int count = unpaidList(order, 100);
    int row = rowAt(mouse, CONTENT_X, UNPAID_TOP, LEFT_PANEL_WIDTH, 0, count, UNPAID_ROWS);
    if (row != -1)
        selectPatient(department.getPatient(order[row]).getId());
}

void BillingScreen::update(sf::Vector2f mouse)
{
    showButton.update(mouse);
    payButton.update(mouse);
    saveButton.update(mouse);
}

void BillingScreen::draw(sf::RenderWindow& window)
{
    float x = CONTENT_X + 20;
    drawPanel(window, CONTENT_X, CONTENT_Y, LEFT_PANEL_WIDTH, 252, "Find a bill");
    patientBox.draw(window);
    showButton.draw(window);
    payButton.draw(window);
    saveButton.draw(window);

    float y = TOTALS_PANEL_Y;
    drawPanel(window, CONTENT_X, y, LEFT_PANEL_WIDTH, 584 - 268, "Hospital totals");
    int billed = department.getTotalBilled();
    int paid = department.getTotalPaid();
    drawText(window, "Total billed", x, y + 54, 14, TEXT_MUTED);
    drawText(window, "Rs " + to_string(billed), x + 150, y + 52, 16, TEXT_DARK, true);
    drawText(window, "Paid", x, y + 80, 14, TEXT_MUTED);
    drawText(window, "Rs " + to_string(paid), x + 150, y + 78, 16, SUCCESS_COLOR, true);
    drawText(window, "Unpaid", x, y + 106, 14, TEXT_MUTED);
    drawText(window, "Rs " + to_string(billed - paid), x + 150, y + 104, 16, DANGER_COLOR, true);
    drawText(window, "UNPAID BILLS (click to open)", x, y + 136, 12, TEXT_MUTED, true);

    int order[100];
    int count = unpaidList(order, 100);
    if (count == 0)
        drawText(window, "All bills are paid.", x, UNPAID_TOP + 8, 14, TEXT_MUTED);
    for (int i = 0; i < count && i < UNPAID_ROWS; i++)
    {
        const Patient& p = department.getPatient(order[i]);
        float ry = UNPAID_TOP + i * ROW_HEIGHT;
        drawRowBackground(window, CONTENT_X + 1, ry, LEFT_PANEL_WIDTH - 2, i % 2 == 1, p.getId() == selectedPatientId);
        drawText(window, "P" + to_string(p.getId()), x, ry + 8, 14, TEXT_DARK, true);
        drawText(window, fitText(p.getName(), 14, 140), x + 50, ry + 8, 14, TEXT_DARK);
        drawText(window, "Rs " + to_string(p.getBill().getTotal()), x + 205, ry + 8, 14, DANGER_COLOR);
    }
    if (count > UNPAID_ROWS)
        drawText(window, "+ " + to_string(count - UNPAID_ROWS) + " more unpaid", x,
                 UNPAID_TOP + UNPAID_ROWS * ROW_HEIGHT + 2, 12, TEXT_MUTED);

    float tx = RIGHT_PANEL_X;
    drawPanel(window, tx, CONTENT_Y, RIGHT_PANEL_WIDTH, 584, "Patient bill");
    if (selectedPatientId == 0)
    {
        drawText(window, "Enter a patient ID and press Show bill,", tx + 28, CONTENT_Y + 70, 16, TEXT_MUTED);
        drawText(window, "or click one of the unpaid bills.", tx + 28, CONTENT_Y + 94, 16, TEXT_MUTED);
        return;
    }

    const Patient& p = department.findPatient(selectedPatientId);
    const Bill& bill = p.getBill();
    drawText(window, fitText(p.getName(), 24, 440), tx + 28, CONTENT_Y + 54, 24, TEXT_DARK, true);
    drawText(window, "P" + to_string(p.getId()) + "  |  " + p.getPriorityName() + "  |  " +
             department.getPatientStatus(p.getId()), tx + 28, CONTENT_Y + 88, 14, TEXT_MUTED);
    drawBadge(window, bill.isPaid() ? "PAID" : "UNPAID", tx + RIGHT_PANEL_WIDTH - 100, CONTENT_Y + 60,
              bill.isPaid() ? SUCCESS_COLOR : DANGER_COLOR);

    float headerY = CONTENT_Y + 126;
    drawText(window, "#", tx + 28, headerY, 13, TEXT_MUTED, true);
    drawText(window, "DESCRIPTION", tx + 70, headerY, 13, TEXT_MUTED, true);
    drawText(window, "AMOUNT (RS)", tx + 520, headerY, 13, TEXT_MUTED, true);

    for (int i = 0; i < ITEM_ROWS && itemScroll + i < bill.getItemCount(); i++)
    {
        BillItem item = bill.getItem(itemScroll + i);
        float ry = headerY + 24 + i * ROW_HEIGHT;
        drawRowBackground(window, tx + 1, ry, RIGHT_PANEL_WIDTH - 2, i % 2 == 1, false);
        drawText(window, to_string(itemScroll + i + 1), tx + 28, ry + 8, 15, TEXT_MUTED);
        drawText(window, fitText(item.getDescription(), 15, 430), tx + 70, ry + 8, 15, TEXT_DARK);
        drawText(window, to_string(item.getAmount()), tx + 520, ry + 8, 15, TEXT_DARK);
    }
    if (bill.getItemCount() > ITEM_ROWS)
        drawText(window, "Scroll to see all " + to_string(bill.getItemCount()) + " items",
                 tx + 28, headerY + 24 + ITEM_ROWS * ROW_HEIGHT + 4, 12, TEXT_MUTED);

    float totalY = CONTENT_Y + 584 - 62;
    sf::RectangleShape line(sf::Vector2f(RIGHT_PANEL_WIDTH - 56, 2));
    line.setPosition(tx + 28, totalY);
    line.setFillColor(BORDER_COLOR);
    window.draw(line);
    drawText(window, "Total", tx + 28, totalY + 14, 20, TEXT_DARK, true);
    drawText(window, "Rs " + to_string(bill.getTotal()), tx + 520, totalY + 14, 20, TEXT_DARK, true);
}
