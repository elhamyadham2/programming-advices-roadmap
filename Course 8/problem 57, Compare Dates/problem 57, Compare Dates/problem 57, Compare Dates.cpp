#include <iostream>
#include <string>

using namespace std;

enum enDateStatus { Before = -1, Equal = 0, After = 1 };

struct stDateInfo
{
    short Day;
    short Month;
    short Year;
};

short ReadNumber(string Message)
{
    short number;
    cout << Message;
    cin >> number;
    return number;
}
stDateInfo ReadDate()
{
    stDateInfo Date;
    Date.Day = ReadNumber("Please Enter Day = ");
    Date.Month = ReadNumber("Please Enter Month = ");
    Date.Year = ReadNumber("Please Enter Year = ");
    return Date;
}
bool IsLeapYear(stDateInfo Date)
{
    return (Date.Year % 4 == 0 && Date.Year % 100 != 0) || (Date.Year % 400 == 0);
}

short NumberOfDaysInAMonth(stDateInfo Date)
{
    if (Date.Month < 1 || Date.Month>12)
        return 0;
    int days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    return (Date.Month == 2) ? (IsLeapYear(Date) ? 29 : 28) :
        days[Date.Month - 1];
}

bool IsLastDayInMonth(stDateInfo Date)
{
    short Days = NumberOfDaysInAMonth(Date);
    return (Date.Day == Days) ? true : false;
}
bool IsLastMonthInYear(stDateInfo Date)
{
    return Date.Month == 12;
}

bool IsDate1BeforeDate2(stDateInfo Date1, stDateInfo Date2)
{
    return (Date1.Year < Date2.Year) ? true :
        (Date1.Year == Date2.Year) ?
        (Date1.Month < Date2.Month) ? true :
        (Date1.Month == Date2.Month) ?
        (Date1.Day < Date2.Day) : false : false;
}
bool IsDate1EqualDate2(stDateInfo Date1, stDateInfo Date2)
{
    return (Date1.Year == Date2.Year && Date1.Month == Date2.Month && Date1.Day == Date2.Day);
}
bool IsDate1AfterDate2(stDateInfo Date1, stDateInfo Date2)
{
    return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));
}

stDateInfo IncreaseDateByOneDay(stDateInfo Date)
{
    if (IsLastDayInMonth(Date))
    {
        if (IsLastMonthInYear(Date))
        {
            Date.Day = 1;
            Date.Month = 1;
            Date.Year++;
        }
        else
        {
            Date.Day = 1;
            Date.Month++;
        }
    }
    else
    {
        Date.Day++;
    }
    return Date;
}

short DayOfWeekOrder(stDateInfo Date)
{
    short a, y, m;
    a = (14 - Date.Month) / 12;
    y = Date.Year - a;
    m = Date.Month + (12 * a) - 2;
    // Gregorian:
    //0:sun, 1:Mon, 2:Tue...etc
    return (Date.Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m)
        / 12)) % 7;
}

string DayShortName(stDateInfo Date)
{
    string arrDayNames[] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };
    return arrDayNames[DayOfWeekOrder(Date)];
}

bool IsWeekEnd(stDateInfo Date)
{
    return (DayShortName(Date) == "Sat" || DayShortName(Date) == "Fri");
}

bool IsBusinessDay(stDateInfo Date)
{
    return !IsWeekEnd(Date);
}

short CalculateVacationDays(stDateInfo DateFrom, stDateInfo DateTo)
{
    short counter = 0;
    while (IsDate1BeforeDate2(DateFrom, DateTo))
    {
        if (IsBusinessDay(DateFrom))
        {
            counter++;
        }
        DateFrom = IncreaseDateByOneDay(DateFrom);
    }
    return counter;
}

short RealNumberOfVacation(stDateInfo DateFrom, short numberOfDays)
{
    short NumberOfWeekends = 0;
    while (IsWeekEnd(DateFrom))
    {
        DateFrom = IncreaseDateByOneDay(DateFrom);
    }
    for (short i = 0; i < numberOfDays; i++)
    {
        DateFrom = IncreaseDateByOneDay(DateFrom);
        if (IsWeekEnd(DateFrom))
        {
            NumberOfWeekends++;
        }
    }
    if (!IsBusinessDay(DateFrom))
    {
        NumberOfWeekends++;
    }
    return (NumberOfWeekends + numberOfDays);
}

stDateInfo EndOfVacationDate(stDateInfo Datefrom, short RealnumberOfVacationDays)
{
    stDateInfo DateTo = Datefrom;
    for (short i = 0; i < RealnumberOfVacationDays; i++)
    {
        DateTo = IncreaseDateByOneDay(DateTo);
    }
    return DateTo;
}

enDateStatus DateStatus(stDateInfo Date1, stDateInfo Date2)
{
    if (IsDate1BeforeDate2(Date1, Date2))
    {
        return enDateStatus::Before;
    }
    else if (IsDate1EqualDate2(Date1, Date2))
    {
        return enDateStatus::Equal;
    }
    else
        return enDateStatus::After;
}

int main()
{
    stDateInfo Date2, Date1;
    cout << "Please enter date 1:\n ";
    Date1 = ReadDate();
    cout << "\nPlease enter date 2:\n ";
    Date2 = ReadDate();

    cout << "Compare Result : " << DateStatus(Date1, Date2);
    return 0;
}
