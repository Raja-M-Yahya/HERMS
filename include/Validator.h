#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <string>

class Validator
{
public:
    static void checkText(std::string text, int maxLength, std::string fieldName);
    static int toNumber(std::string text, std::string fieldName);
    static std::string trim(std::string text);
};

#endif
