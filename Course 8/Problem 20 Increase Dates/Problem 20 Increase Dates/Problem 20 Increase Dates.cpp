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

bool IsLastDayInMonth(stDate& Date)
{
    return(Date.day == DaysInMonth(Date.year, Date.month));
}
bool IsLastMonthInYear(stDate& Date)
{
    return (Date.month == 12);
}

void PrintIsLastDayInMonth(stDate& Date)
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

stDate AddDaytoDate(stDate &Date)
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
short DifferaceInDates(stDate Date1, stDate Date2, bool IncludeEndDay = false)
{
    short Differace = 0;
    switch (DateStatues(Date1, Date2))
    {
    case(enDateStatues::less):
    {
        while (DateStatues(Date1, Date2) == enDateStatues::less)
        {
            Date1 = AddDaytoDate(Date1);
            Differace++;

        }
        return IncludeEndDay ? ++Differace : Differace;
    }
    case(enDateStatues::more):
    {
        while (DateStatues(Date1, Date2) == enDateStatues::more)
        {
            Date2 = AddDaytoDate(Date2);
            Differace++;
            DifferaceInDates(Date2, Date1);

        }
        return IncludeEndDay ? (++Differace * -1) : (Differace * -1);
    }
    }

}
void AddXDaysToDate(stDate &Date, short number)
{
    for (short i = 0; i < number; i++)
    {
        AddDaytoDate(Date);
    }
}

void IncreaseDateByOneWeek(stDate &Date)
{
    AddXDaysToDate(Date, 7);
}
void IncreaseDateByXWeeks(stDate& Date, short number)
{
    for (short i = 0; i < number; i++)
    {
        IncreaseDateByOneWeek(Date);
    }
}

stDate IncreaseDateByOneMonth(stDate& Date)
{
    if (Date.month == 12)
    {
        Date.year++;
        Date.month = 1;
        Date.day = 1;
        return Date;
    }
    else
    {
        Date.month++;
    }
    if (Date.day>DaysInMonth(Date.year,Date.month))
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
        IncreaseDateByOneMonth(Date);
    }
}

void IncreaseDateByOneYear(stDate& Date)
{
    Date.year++;
}
void IncreaseDateByXYears(stDate& Date, short number)
{
    for (short i = 0; i < number; i++)
    {
        IncreaseDateByOneYear(Date);
    }
}

void IncreaseDateByOneDecade(stDate& Date)
{
    IncreaseDateByXYears(Date, 10);
}
void IncreaseDateByXDecade(stDate& Date, short number)
{
    for (short i = 0; i < number; i++)
    {
        IncreaseDateByOneDecade(Date);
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

    AddDaytoDate(Date1);
    cout << "Date After adding 1 Day: "; PrintDate(Date1);
    AddXDaysToDate(Date1,10);
    cout << "Date After adding 10 Days: "; PrintDate(Date1);

    IncreaseDateByOneWeek(Date1);
    cout << "Date After Adding 1 week: "; PrintDate(Date1);
    IncreaseDateByXWeeks(Date1, 10);
    cout << "Date After Adding 10 weeks: "; PrintDate(Date1);

    IncreaseDateByOneMonth(Date1);
    cout << "Date After Adding 1 month: "; PrintDate(Date1);
    IncreaseDateByXMonths(Date1, 5);
    cout << "Date After adding 5 month: "; PrintDate(Date1);

    IncreaseDateByOneYear(Date1);
    cout << "Date After Adding 1 year: "; PrintDate(Date1);
    IncreaseDateByXYears(Date1, 10);
    cout << "Date After adding 10 year: "; PrintDate(Date1);

    IncreaseDateByOneDecade(Date1);
    cout << "Date After Adding 1 decade: "; PrintDate(Date1);
    IncreaseDateByXDecade(Date1, 10);
    cout << "Date After adding 10 decades: "; PrintDate(Date1);



    return 0;
}