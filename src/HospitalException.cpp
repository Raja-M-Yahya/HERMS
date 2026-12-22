#include "HospitalException.h"
using namespace std;

HospitalException::HospitalException(int code, string message)
{
    errorCode = code;
    errorMessage = message;
}

int HospitalException::getCode() const
{
    return errorCode;
}

string HospitalException::getMessage() const
{
    return errorMessage;
}
