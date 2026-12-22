#ifndef RESOURCE_H
#define RESOURCE_H

#include <iostream>
#include <string>

class Resource
{
protected:
    int id;
    int occupantId;

public:
    Resource(int i);
    virtual ~Resource();

    int getId() const;
    int getOccupantId() const;
    bool isFree() const;

    void assignTo(int patientId);
    void release();

    virtual std::string getType() const = 0;
    virtual std::string getDetails() const = 0;
    virtual int getCharge() const = 0;
    virtual void display(std::ostream& out) const;

    friend std::ostream& operator<<(std::ostream& out, const Resource& r);
};

#endif
