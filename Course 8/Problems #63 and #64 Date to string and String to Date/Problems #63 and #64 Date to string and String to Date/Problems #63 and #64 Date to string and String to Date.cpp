#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

struct stDate
{
    short Day;
    short Month;
    short Year;
};

vector <string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    short pos = 0;
    string sWord;
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + Delim.length());
    }
    if (S1 != "")
    {
        vString.push_back(S1);
    }
    return vString;
}
stDate StringToDate(string DateString)
{
    stDate Date;
    vector<string>vDate;
    vDate = SplitString(DateString, "/");
    Date.Day = stoi(vDate[0]);
    Date.Month = stoi(vDate[1]);
    Date.Year = stoi(vDate[2]);
    return Date;
}
string DateToString(stDate Date)
{
    return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);
}
string ReadDate(string message)
{
    string DateString;
    cout << message;
    getline(cin >> ws, DateString);
    return DateString;
}
int main()
{
    string DateString;
    DateString = ReadDate("Please Enter the Date: \n");
    stDate Date = StringToDate(DateString);
    cout << "\nDay:" << Date.Day << endl;
    cout << "Month:" << Date.Month << endl;
    cout << "Year:" << Date.Year << endl;

    cout << "\nYou Entered: " << DateToString(Date) << "\n";
    system("pause>0");
    return 0;

}
