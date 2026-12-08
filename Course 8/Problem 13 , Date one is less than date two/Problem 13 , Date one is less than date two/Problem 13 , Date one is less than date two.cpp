#include <iostream>
#include <string>

using namespace std;
enum enDateStatues
{
    less = 1,
    equal = 2,
    more = 3,
};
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
    Date.day = ReadNumber("Please Enter a Day: ");
    Date.month = ReadNumber("Please Enter a Month: ");
    Date.year = ReadNumber("Please Enter a Year: ");
    return Date;
}
enDateStatues CompareDates(stDate &Date1,stDate &Date2)
{
    return (Date1.year > Date2.year) ? enDateStatues::more :
        (Date1.year < Date2.year) ? enDateStatues::less :
        (Date1.month > Date2.month) ? enDateStatues::more :
        (Date1.month < Date2.month) ? enDateStatues::less :
        (Date1.day > Date2.day) ? enDateStatues::more :
        (Date1.day < Date2.day) ? enDateStatues::less : enDateStatues::equal;
}

void PrintDateStatus(stDate &Date1, stDate &Date2)
{
    switch (CompareDates(Date1, Date2))
    {
    case(enDateStatues::more):
    {
        cout << "Date 1 is More Than Date 2.";
        break;
    }  
    case(enDateStatues::less):
    {
        cout << "Date 1 is Less Than Date 2.";
        break;
    }
    case(enDateStatues::equal):
    {
        cout << "Date1 is Equal To Date 2";
        break;
    }
    }
}
int main()
{
    stDate Date1, Date2;
    cout << "Date 1 Info: \n";
    Date1 = ReadDate();
    cout << "\nDate 2 Info: \n";
    Date2 = ReadDate();
    PrintDateStatus(Date1, Date2);
    system("pause>0");

}

