#include <iostream>
#include <string>

using namespace std;

short ReadNumber(string message)
{
    cout << message;
    short Number;
    cin >> Number;
    return Number;
}

int FormulaToCalculateDayInAWeek(short year, short month,short day)
{
    short a = (14 - month) / 12;
    short y = year - a;
    short m = month + (12 * a) - 2;
    short d = (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
    return d;
}
string NameOfTheDay(short year, short month, short day)
{
    string arrOfDaysOfTheWeek[7] = { "Sunday","Monday","Tuesday","Wendesday","Thursday","Friday","Saturday" };
    return arrOfDaysOfTheWeek[FormulaToCalculateDayInAWeek(year, month, day)];
}


int main()
{
    short year = ReadNumber("Please enter the year  : ");
    short month = ReadNumber("Please enter the month : ");
    short day = ReadNumber("Please enter the day   : ");
    cout << "The day is " << NameOfTheDay(year, month, day) << endl;
    system("pause");
}