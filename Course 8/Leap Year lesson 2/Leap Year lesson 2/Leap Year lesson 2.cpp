#include <iostream>
#include <string>

using namespace std;

short ReadNumber(string message)
{
    cout << message << endl;
    short number;
    cin >> number;
    return number;
}
bool IsLeapYear(short number)
{
    return (((number % 400) == 0) || (((number % 4) == 0) && ((number % 100) != 0))) ? true : false;
}
void LeapYear(short number)
{
    if (IsLeapYear(number))
    {
        cout << "This Year " << number << " Is a leap Year" << endl;
    }
    else
    {
        cout << "This Year " << number << " Is NOT a leap Year" << endl;
    }
}

int main()
{
    LeapYear(ReadNumber("Please Enter the Year: "));
    system("pause");
}
