#include <iostream>
#include <string>

using namespace std;
struct stDate
{
    short month;
    short day;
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
short NumberOfDayInaMonth(short year,short month)
{
    if (month < 1 || month >12)
    {
        return 0;
    }
    short arrOfDaysInaMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    return (month == 2) ? IsLeapYear(year) ? 29 : 28 : arrOfDaysInaMonth[month - 1];
}
short NumberOfDaysToTheNeededDay(short year, short month, short day)
{
    short FinalNumberOfDays = 0;
    for (int i = 1; i < month; i++)
    {
        FinalNumberOfDays += NumberOfDayInaMonth(year, i);
    }
    FinalNumberOfDays += day;
    return FinalNumberOfDays;
}

stDate DateInfo(short year, short day)
{
    stDate Date;
    Date.year = year;
    for (short i = 1; i <= 12; i++)
    {
        if (day <= NumberOfDayInaMonth(year, i))
        {
            Date.month = i;
            Date.day = day;
            return Date;
        }
        day -= NumberOfDayInaMonth(year, i);
    }
    return Date;
    
}



void DateOfTheDay(short year,short day)
{
    stDate Date = DateInfo(year, day);
    cout << "The Date is : "
        << Date.day << '/'
        << Date.month << '/'
        << Date.year << endl;
}
int main()
{
    short year = ReadNumber("Please enter the year : ");
    short month = ReadNumber("Please enter the month : ");
    short day = ReadNumber("Please enter the day : ");
    //cout << "The number of Days is : " << NumberOfDaysToTheNeededDay(year, month, day)<<endl;
    short Days = NumberOfDaysToTheNeededDay(year, month, day);
    DateOfTheDay(year, Days);
    system("pause>0");
}
