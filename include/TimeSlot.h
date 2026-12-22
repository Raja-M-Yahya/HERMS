#ifndef TIMESLOT_H
#define TIMESLOT_H

#include <iostream>
#include <string>

class TimeSlot
{
private:
    int hour;
    int minute;

public:
    TimeSlot();
    TimeSlot(int h, int m);
    TimeSlot(std::string text);

    int getHour() const;
    int getMinute() const;
    void setTime(int h, int m);
    std::string toString() const;

    bool operator==(const TimeSlot& other) const;
    bool operator<(const TimeSlot& other) const;
    friend std::ostream& operator<<(std::ostream& out, const TimeSlot& t);
};

#endif
