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

short DayOfTheWeekOrder(short day, short month, short year)
{
    short a, y, m;
    a = (14 - month) / 12;
    y = year - a;
    m = month + (12 * a) - 2;
    // Gregorian:
    //0:sun, 1:Mon, 2:Tue...etc
    return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m)
        / 12)) % 7;
}
short DayOfTheWeekOrder(stDate Date)
{
    return (DayOfTheWeekOrder(Date.day, Date.month, Date.year));
}
string PrintDayOfTheWeek(stDate Date)
{
    string arrOfDays[7] = {"Sun","Mon","Tue","Wen","Thur","Fri","Sat"};
    return arrOfDays[DayOfTheWeekOrder(Date)];
}
void PrintDate(stDate Date)
{
    
    cout << "Date is :" << PrintDayOfTheWeek(Date) << ". " << Date.day << "/" << Date.month << "/" << Date.year << ".";
}

bool IsEndOfTheWeek(stDate Date)
{
    return (PrintDayOfTheWeek(Date) == "Sat");
}
void EndOfTheWeek(stDate Date)
{
    if (IsEndOfTheWeek(Date))
    {
        cout << "Yes, This is the end of the week." << endl;
    }
    else
    {
        cout << "No, This is not the end of the week." << endl;
    }
}

bool IsWeekEnd(stDate Date)
{
    string DayOfTheWeek = PrintDayOfTheWeek(Date);
    return (DayOfTheWeek == "Sat" || DayOfTheWeek == "Fri");
}
void WeekEnd(stDate Date)
{
    if (IsWeekEnd(Date))
    {
        cout << "Yes, This is the WeekEnd." << endl;
    }
    else
    {
        cout << "No, This is not the WeekEnd." << endl;
    }
}

void BusinessDay(stDate Date)
{
    if (IsWeekEnd(Date))
    {
        cout << "No, This isn't  a Business Day." << endl;
    }
    else
    {
        cout << "Yes, This is a Business Day." << endl;
    }
}

short DaysUntilTheEndOfTheWeek(stDate Date)
{
    short RemainingDays;
    RemainingDays = 6 - DayOfTheWeekOrder(Date);
    return RemainingDays;
}
void PrintDaysUntilTheEndOfTheWeek(stDate Date)
{
    cout << "Days Until The End Of The Week : " << DaysUntilTheEndOfTheWeek(Date) << endl;
}

short DaysUntilTheEndOfTheMonth(stDate Date)
{
    short RemainingDays;
    RemainingDays = DaysInMonth(Date.year, Date.month) - Date.day;
    return RemainingDays;
}
void PrintDaysUntilTheEndOfTheMonth(stDate Date)
{
    cout << "Days Until The End Of The Month : " << DaysUntilTheEndOfTheMonth(Date) << endl;
}

short DaysUntilTheEndOfTheYear(stDate Date)
{
    short RemainingDays = DaysUntilTheEndOfTheMonth(Date);

    for (short Month = Date.month + 1; Month <= 12; Month++)
    {
        RemainingDays += DaysInMonth(Date.year, Month);
    }

    return RemainingDays;
}
void PrintDaysUntilTheEndOfTheYear(stDate Date)
{
    cout << "Days Until The End Of The Year : " << DaysUntilTheEndOfTheYear(Date) << endl;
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

stDate AddDaytoDate(stDate& Date)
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
        }
        return IncludeEndDay ? (++Differace * -1) : (Differace * -1);
    }
    }

}
void AddXDaysToDate(stDate& Date, short number)
{
    for (short i = 0; i < number; i++)
    {
        AddDaytoDate(Date);
    }
}

void IncreaseDateByOneWeek(stDate& Date)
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
    if (Date.day > DaysInMonth(Date.year, Date.month))
    {
        Date.day = DaysInMonth(Date.year, Date.month);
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
int main()
{
    stDate Date1 = ReadDate();

    /*AddDaytoDate(Date1);
    cout << "Date After adding 1 Day: "; PrintDate(Date1);
    AddXDaysToDate(Date1, 10);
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
    cout << "Date After adding 10 decades: "; PrintDate(Date1);*/

    PrintDate(Date1);

    cout << "\nIs it The end of the week?\n";
    EndOfTheWeek(Date1);

    cout << "\nIs it The WeekEnd?\n";
    WeekEnd(Date1);

    cout << "\nIs it a Business Day?\n";
    BusinessDay(Date1);

    PrintDaysUntilTheEndOfTheWeek(Date1);
    PrintDaysUntilTheEndOfTheMonth(Date1);
    PrintDaysUntilTheEndOfTheYear(Date1);

    return 0;
}