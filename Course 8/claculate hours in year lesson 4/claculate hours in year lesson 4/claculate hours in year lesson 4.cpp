#include <iostream>
#include <string>

using namespace std;

short ReadNumber(string message)
{
    cout << message;
    short number;
    cin >> number;
    return number;
}

bool IsLeapYear(short Year)
{
    return ((Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0));
}

int NumberOfDays(short Year)
{
    return (IsLeapYear(Year) ? 366 : 365);
}
int NumberOfHours(short Year)
{
    return (NumberOfDays(Year) * 24);
}
int NumberOfMinutes(short Year)
{
    return (NumberOfHours(Year) * 60);
}
int NumberOfSeconds(short Year)
{
    return (NumberOfMinutes(Year) * 60);
}

int main()
{
    short Year = ReadNumber("Pleae enter a year: ");
    cout << "Number Of Days In This Year = " << NumberOfDays(Year) << endl;
    cout << "Number Of Hours In This Year = " << NumberOfHours(Year) << endl;
    cout << "Number of Minutes In This Year = " << NumberOfMinutes(Year) << endl;
    cout << "Number of Seconds In This Year = " << NumberOfSeconds(Year) << endl;

}
