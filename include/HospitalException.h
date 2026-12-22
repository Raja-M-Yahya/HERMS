#ifndef HOSPITALEXCEPTION_H
#define HOSPITALEXCEPTION_H

#include <string>

class HospitalException
{
private:
    int errorCode;
    std::string errorMessage;

public:
    enum { INVALID_INPUT = 1, NOT_FOUND = 2, RESOURCE_BUSY = 3, RESOURCE_FREE = 4,
           LIST_FULL = 5, FILE_ERROR = 6, NOT_ALLOWED = 7 };

    HospitalException(int code, std::string message);

    int getCode() const;
    std::string getMessage() const;
};

#endif
