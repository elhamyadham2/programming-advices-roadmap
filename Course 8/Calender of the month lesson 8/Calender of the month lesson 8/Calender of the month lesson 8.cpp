#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

short ReadNumber(string message)
{
    cout << message;
    short Number;
    cin >> Number;
    return Number;
}
bool IsLeapYear(short Year)
{
    return ((Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0));
}
short NumberOfDaysInaMonth(short Year, short Month)
{
    if (Month < 1 || Month >12)
    {
        return 0;
    }
    return (Month == 2) ? IsLeapYear(Year) ? 29 : 28 : (Month == 4 || Month == 6 || Month == 9 || Month == 11) ? 30 : 31;
}
int DayIndex(short year, short month, short day)
{
    short a = (14 - month) / 12;
    short y = year - a;
    short m = month + (12 * a) - 2;
    short d = (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
    return d;
}
void PrintDaysOfTheMonth(short year, short month)
{
    short FirstDayOfTheMonth = DayIndex(year, month, 1);
    short numberOfDays = NumberOfDaysInaMonth(year, month);
    int j= FirstDayOfTheMonth;
    for (int i = 0; i < FirstDayOfTheMonth; i++)
    {
        printf("%4s", "");
    }
    for (int i = 1; i <= numberOfDays; i++)
    {
        printf("%4d", i);
        
        if (++j == 7)
        {
            j = 0;
            cout << endl;
            
        }
    }
}
string MonthName(short month)
{
    string arrOfMonths[12] = {"Jan","Feb","Mar","Apr","May","Jun","July","Aug","Sep","Oct","Nov","Dec"};
    return arrOfMonths[month - 1];
}

void CalenderFormat(short year, short month)
{
    cout << "\n---------------------------" << MonthName(month) << "-------------------------------------\n";
    cout << setw(4) << "Sun"<< setw(4) << "Mon" << setw(4) << "Tue" << setw(4) << "Wen"
        << setw(4) << "Thu"  << setw(4) << "Fri" << setw(4) << "Sat" << endl;
    PrintDaysOfTheMonth(year, month);
}
void EntireCalenderFormate(short year)
{
    for (int i = 1; i <= 12; i++)
    {
        cout << "\n---------------------------" << MonthName(i) << "-------------------------------------\n";
        cout << setw(4) << "Sun" << setw(4) << "Mon"  << setw(4) << "Tue"  << setw(4) << "Wen" 
            << setw(4) << "Thu"  << setw(4) << "Fri"  << setw(4) << "Sat" << endl;
        PrintDaysOfTheMonth(year, i);
        cout << "\n-------------------------------------------------------------------------------------------------\n";
    }
}

int main()
{
    short year = ReadNumber("Pleae enter the year   : ");
    //short month = ReadNumber("Please enter the month : ");
    //CalenderFormat(year, month);
    cout << "The Entire Calender: " << endl;
    EntireCalenderFormate(year);
    cout << endl;
    system("pause");

}