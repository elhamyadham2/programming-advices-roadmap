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

short NumberOfDays(short Year)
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

short NumberOfDaysInaMonth(short Year,short Month)
{
    if (Month < 1 || Month >12)
    {
        return 0;
    }
    /*if (Month == 2)
    {
        return IsLeapYear(Year) ? 29 : 28;
    }
    short arr31Months[7] = { 1,3,5,7,8,10,12 };
    for (int i : arr31Months)
    {
        if (Month == i)
        {
            return 31;
        }
    }
    return 30;*/

    return (Month == 2) ? IsLeapYear(Year) ? 29 : 28 : (Month == 4 || Month == 6 || Month == 9 || Month == 11) ? 30 : 31;
}
int NumberOfHoursInaMonth(short Year, short Month)
{
    return (NumberOfDaysInaMonth(Year, Month) * 24);
}
int NumberOfMinutesInaMonth(short Year, short Month)
{
    return (NumberOfHoursInaMonth(Year, Month) * 60);
}
int NumberOfSecondsInaMonth(short Year, short Month)
{
    return (NumberOfMinutesInaMonth(Year, Month) * 60);
}

int main()
{
    short Year = ReadNumber("Pleae enter a year: ");
    short Month = ReadNumber("Please enter a month: ");
   /* cout << "Number Of Days In This Year = " << NumberOfDays(Year) << endl;
    cout << "Number Of Hours In This Year = " << NumberOfHours(Year) << endl;
    cout << "Number of Minutes In This Year = " << NumberOfMinutes(Year) << endl;
    cout << "Number of Seconds In This Year = " << NumberOfSeconds(Year) << endl;*/
    cout << "\n-----------------------------------------------------------------------\n";
    cout << "Number Of Days In This Month = " << NumberOfDaysInaMonth(Year,Month) << endl;
    cout << "Number Of Hours In This Year = " << NumberOfHoursInaMonth(Year, Month) << endl;
    cout << "Number of Minutes In This Year = " << NumberOfMinutesInaMonth(Year, Month) << endl;
    cout << "Number of Seconds In This Year = " << NumberOfSecondsInaMonth(Year, Month) << endl;

}
