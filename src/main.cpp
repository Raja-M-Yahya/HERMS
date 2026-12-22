#include <iostream>
#include "HospitalApp.h"
#include "HospitalException.h"
using namespace std;

int main()
{
    try
    {
        HospitalApp app;
        app.run();
    }
    catch (HospitalException& e)
    {
        cout << "Error " << e.getCode() << ": " << e.getMessage() << "\n";
        return 1;
    }
    return 0;
}
