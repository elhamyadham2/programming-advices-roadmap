#pragma warning(disable : 4996)
#include <iostream>
#include <string>
#include <ctime>

using namespace std;

struct stDate
{
    short day;
    short month;
    short year;
};
enum enDateStatues
{
    more = 1,
    less = 2,
    equal = 3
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

enDateStatues DateStatues(stDate Date1, stDate Date2)
{
    return (Date1.year > Date2.year) ? enDateStatues::more :
        (Date1.year < Date2.year) ? enDateStatues::less :
        (Date1.month > Date2.month) ? enDateStatues::more :
        (Date1.month < Date2.month) ? enDateStatues::less :
        (Date1.day > Date2.day) ? enDateStatues::more :
        (Date1.day < Date2.day) ? enDateStatues::less : enDateStatues::equal;
}

bool IsFirstDayInMonth(stDate Date)
{
    return(Date.day == 1);
}
bool IsFirstMonthInYear(stDate Date)
{
    return (Date.month == 1);
}

stDate DecreaseDateByOneDay(stDate& Date)
{
    if (IsFirstDayInMonth(Date) && IsFirstMonthInYear(Date))
    {
        --Date.year;
        Date.month = 12;
        Date.day = 31;
        return Date;
    }
    if (IsFirstDayInMonth(Date))
    {
        --Date.month;
        Date.day = DaysInMonth(Date.year, Date.month);
        return Date;
    }
    --Date.day;
    return Date;
}
void DecreaseXDaysToDate(stDate& Date, short number)
{
    for (short i = 0; i < number; i++)
    {
        DecreaseDateByOneDay(Date);
    }
}

void DecreaseDateByOneWeek(stDate& Date)
{
    DecreaseXDaysToDate(Date, 7);
}
void DecreaseDateByXWeeks(stDate& Date, short number)
{
    for (short i = 0; i < number; i++)
    {
        DecreaseDateByOneWeek(Date);
    }
}

stDate DecreaseDateByOneMonth(stDate& Date)
{
    if (Date.month == 1)
    {
        --Date.year;
        Date.month = 12;
        Date.day = 31;
        return Date;
    }
    else
    {
        --Date.month;
    }
    if (Date.day > DaysInMonth(Date.year, Date.month))
    {
        Date.day == DaysInMonth(Date.year, Date.month);
        return Date;
    }
    return Date;
}
void IncreaseDateByXMonths(stDate& Date, short number)
{
    for (short i = 0; i < number; i++)
    {
        DecreaseDateByOneMonth(Date);
    }
}

void DecreaseDateByOneYear(stDate& Date)
{
    Date.year--;
}
void DecreaseDateByXYears(stDate& Date, short number)
{
    for (short i = 0; i < number; i++)
    {
        DecreaseDateByOneYear(Date);
    }
}

void DecreaseDateByOneDecade(stDate& Date)
{
    DecreaseDateByXYears(Date, 10);
}
void DecreaseDateByXDecade(stDate& Date, short number)
{
    for (short i = 0; i < number; i++)
    {
        DecreaseDateByOneDecade(Date);
    }
}


stDate CurrentDate()
{
    stDate Date;
    time_t t = time(0);
    tm* now = localtime(&t);
    Date.year = now->tm_year + 1900;
    Date.month = now->tm_mon + 1;
    Date.day = now->tm_mday;
    return Date;
}
void PrintDate(stDate Date)
{
    cout << Date.day << " / " << Date.month << " / " << Date.year << endl;
}
int main()
{
    stDate Date1 = ReadDate();

    DecreaseDateByOneDay(Date1);
    cout << "Date After Decreasing 1 Day: "; PrintDate(Date1);
    DecreaseXDaysToDate(Date1, 10);
    cout << "Date After adding 10 Days: "; PrintDate(Date1);

    DecreaseDateByOneWeek(Date1);
    cout << "Date After Adding 1 week: "; PrintDate(Date1);
    DecreaseDateByXWeeks(Date1, 10);
    cout << "Date After Adding 10 weeks: "; PrintDate(Date1);

    DecreaseDateByOneMonth(Date1);
    cout << "Date After Adding 1 month: "; PrintDate(Date1);
    IncreaseDateByXMonths(Date1, 5);
    cout << "Date After adding 5 month: "; PrintDate(Date1);

    DecreaseDateByOneYear(Date1);
    cout << "Date After Adding 1 year: "; PrintDate(Date1);
    DecreaseDateByXYears(Date1, 10);
    cout << "Date After adding 10 year: "; PrintDate(Date1);

    DecreaseDateByOneDecade(Date1);
    cout << "Date After Adding 1 decade: "; PrintDate(Date1);
    DecreaseDateByXDecade(Date1, 10);
    cout << "Date After adding 10 decades: "; PrintDate(Date1);



    return 0;
}