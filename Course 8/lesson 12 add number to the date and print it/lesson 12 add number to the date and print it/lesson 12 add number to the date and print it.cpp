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
bool IsLeapYear(short year)
{
    return (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
}

short NumberOfDaysInMonth(short month,short year)
{
    if (month < 1 || month>12)
    {
        return 0;
    }

    short monthDays[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    return (month == 2) ? (IsLeapYear(year) ? 29 : 28) : monthDays[month - 1];

}

stDate AddedDays(short day, short month, short year, short addedDays)
{
    stDate Date;
    Date.year = year;
    Date.month = month;
    Date.day = day;
    while (addedDays > 0)
    {
        short DaysInCurrentMonth = NumberOfDaysInMonth(Date.month, Date.year);
        short RemaingDaysInMonth = DaysInCurrentMonth - Date.day;
        if (addedDays <= RemaingDaysInMonth)
        {
            Date.day += addedDays;
            return Date;
        }
        addedDays -= RemaingDaysInMonth;
        Date.day = 0;
        Date.month++;
        if (Date.month == 13)
        {
            Date.month = 1;
            Date.year++;
        }
    }
    return Date;
}
void PrintDate(stDate date)
{
    cout << date.day << " / " << date.month << " / " << date.year << ".\n";
}

int main()
{
    stDate Date;
    short day = ReadNumber("Please Enter the day : ");
    short month = ReadNumber("Please Enter the month : ");
    short year = ReadNumber("Please Enter the month : ");
    short addedDays = ReadNumber("Please Enter the number of days you want to add : ");
    cout << "The Date after adding [" << addedDays << "] is ";
    Date = AddedDays(day, month, year, addedDays);
    PrintDate(Date);
    system("pause");
}