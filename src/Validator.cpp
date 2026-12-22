#include "Validator.h"
#include "HospitalException.h"
using namespace std;

string Validator::trim(string text)
{
    int start = 0;
    int end = (int)text.length() - 1;
    while (start <= end && (text[start] == ' ' || text[start] == '\t'))
        start++;
    while (end >= start && (text[end] == ' ' || text[end] == '\t'))
        end--;
    return text.substr(start, end - start + 1);
}

void Validator::checkText(string text, int maxLength, string fieldName)
{
    if (trim(text) == "" || (int)text.length() > maxLength ||
        text.find('|') != string::npos || text.find('\n') != string::npos ||
        text.find('\r') != string::npos)
    {
        throw HospitalException(HospitalException::INVALID_INPUT,
                                fieldName + " must be 1 to " + to_string(maxLength) +
                                " characters and cannot contain |.");
    }
}

int Validator::toNumber(string text, string fieldName)
{
    text = trim(text);
    if (text == "" || text.length() > 9)
        throw HospitalException(HospitalException::INVALID_INPUT,
                                fieldName + " must be a whole number.");
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
            throw HospitalException(HospitalException::INVALID_INPUT,
                                    fieldName + " must be a whole number.");
    }
    return stoi(text);
}
