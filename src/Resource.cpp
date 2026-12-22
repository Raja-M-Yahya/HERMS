#include "Resource.h"
#include "HospitalException.h"
using namespace std;

Resource::Resource(int i)
{
    if (i <= 0 || i > 99999)
        throw HospitalException(HospitalException::INVALID_INPUT,
                                "Resource ID must be between 1 and 99999.");
    id = i;
    occupantId = 0;
}

Resource::~Resource()
{
}

int Resource::getId() const
{
    return id;
}

int Resource::getOccupantId() const
{
    return occupantId;
}

bool Resource::isFree() const
{
    return occupantId == 0;
}

void Resource::assignTo(int patientId)
{
    if (!isFree())
        throw HospitalException(HospitalException::RESOURCE_BUSY,
                                "Resource is already occupied.");
    if (patientId <= 0)
        throw HospitalException(HospitalException::INVALID_INPUT,
                                "Patient ID must be positive.");
    occupantId = patientId;
}

void Resource::release()
{
    if (isFree())
        throw HospitalException(HospitalException::RESOURCE_FREE,
                                "Resource is already free.");
    occupantId = 0;
}

void Resource::display(ostream& out) const
{
    out << "#" << id << " " << getType();
}

ostream& operator<<(ostream& out, const Resource& r)
{
    r.display(out);
    out << " | ";
    if (r.isFree())
        out << "free";
    else
        out << "patient P" << r.occupantId;
    return out;
}
