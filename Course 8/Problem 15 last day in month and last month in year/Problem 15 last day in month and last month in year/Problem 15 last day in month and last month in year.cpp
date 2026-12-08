#include <iostream>
#include <string>

using namespace std;

struct stDate
{
    short day;
    short month;
    short year;
};
short ReadNumber(string message)
{
    cout << message;
    short number;
    cin >> number;
    return number;
}
stDate ReadDate()
{
    stDate Date;
    Date.day = ReadNumber("Please enter Day: ");
    Date.month = ReadNumber("Please enter Month: ");
    Date.year = ReadNumber("Please enter Year: ");
    return Date;
}
bool IsLeapYear(short year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
short DaysInMonth(short year, short month)
{
    if (month < 1 || month>12)
        return 0;
    short days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    return (month == 2) ? (IsLeapYear(year) ? 29 : 28) : days[month - 1];
}

bool IsLastDayInMonth(stDate &Date)
{
    return(Date.day == DaysInMonth(Date.year, Date.month));
}
bool IsLastMonthInYear(stDate &Date)
{
    return (Date.month == 12);
}

void PrintIsLastDayInMonth(stDate &Date)
{
    if (IsLastDayInMonth(Date))
    {
        cout << "\nYes,This is the last day in the month.\n";
    }
    else
    {
        cout << "\nNo,This is not the last day in the month.\n";
    }
}
void PrintIsLastMonthInYear(stDate& Date)
{
    if (IsLastMonthInYear(Date))
    {
        cout << "\nYes,This is the last month in the year.\n";
    }
    else
    {
        cout << "\nNo,This is not the last month in the year.\n";
    }
}

stDate AddDaytoDate(stDate Date)
{
    if (IsLastDayInMonth(Date) && IsLastMonthInYear(Date))
    {
        Date.year++;
        Date.month = 1;
        Date.day = 1;
        return Date;
    }
    if (IsLastDayInMonth(Date))
    {
        Date.month++;
        Date.day = 1;
        return Date;
    }
    Date.day++;
    return Date;
}
void PrintDate(stDate Date)
{
    cout << "The Date is : " << Date.day << " / " << Date.month << " / " << Date.year << endl;
}
int main()
{
    stDate Date1 = ReadDate();
    //rintIsLastDayInMonth(Date1);
    //PrintIsLastMonthInYear(Date1);
    PrintDate(AddDaytoDate(Date1));
    PrintDate(Date1);
    return 0;
}