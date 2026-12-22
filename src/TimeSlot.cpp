#include "TimeSlot.h"
#include "HospitalException.h"
#include "Validator.h"
using namespace std;

TimeSlot::TimeSlot()
{
    hour = 0;
    minute = 0;
}

TimeSlot::TimeSlot(int h, int m)
{
    setTime(h, m);
}

TimeSlot::TimeSlot(string text)
{
    text = Validator::trim(text);
    int colon = (int)text.find(':');
    if (colon <= 0 || colon == (int)text.length() - 1)
        throw HospitalException(HospitalException::INVALID_INPUT,
                                "Time must look like 10:30.");
    int h = Validator::toNumber(text.substr(0, colon), "Hour");
    int m = Validator::toNumber(text.substr(colon + 1), "Minute");
    setTime(h, m);
}

int TimeSlot::getHour() const
{
    return hour;
}

int TimeSlot::getMinute() const
{
    return minute;
}

void TimeSlot::setTime(int h, int m)
{
    if (h < 0 || h > 23 || m < 0 || m > 59)
        throw HospitalException(HospitalException::INVALID_INPUT,
                                "Time must be between 00:00 and 23:59.");
    hour = h;
    minute = m;
}

string TimeSlot::toString() const
{
    string text = "";
    if (hour < 10)
        text += "0";
    text += to_string(hour) + ":";
    if (minute < 10)
        text += "0";
    text += to_string(minute);
    return text;
}

bool TimeSlot::operator==(const TimeSlot& other) const
{
    return hour == other.hour && minute == other.minute;
}

bool TimeSlot::operator<(const TimeSlot& other) const
{
    if (hour != other.hour)
        return hour < other.hour;
    return minute < other.minute;
}

ostream& operator<<(ostream& out, const TimeSlot& t)
{
    out << t.toString();
    return out;
}
