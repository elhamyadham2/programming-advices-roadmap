#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;
const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";

// --- Structs & Enums (Placed at top for global visibility) ---
struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

struct sUser
{
    string Name;
    short Password;
    short Permisions;
    bool MarkUserForDelete = false;
};

enum enUserPermissions
{
    eAll = -1,
    eUserListClients = 1 << 0,   // 1
    eUserAddNewClient = 1 << 1,  // 2
    eUserDeleteClient = 1 << 2,  // 4
    eUserUpdateClient = 1 << 3,  // 8
    eUserFindClient = 1 << 4,    // 16
    eUserTransactions = 1 << 5,  // 32
    eUserManageUsers = 1 << 6    // 64
};

enum enMainMenueOptions {
    eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
    eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
    eManageUsersOpt = 7, eExit = 8
};

enum enTransactionsMenueOptions { eDeposit = 1, eWithdraw = 2, eShowTotalBalance = 3, eShowMainMenue = 4 };

enum enManegeUsers {
    enListUsers = 1,
    enAddNewUsers = 2,
    enDeleteUser = 3,
    enUpdateUser = 4,
    enFindUser = 5,
    enMainMenu = 6
};

// Global Current User
sUser CurrentUser;

// --- Forward Declarations ---
vector<sUser> LoadUsersDateFromFile(string FileName);
void ShowMainMenue();
void ShowTransactionsMenue();
void ShowMangeUsersMenue();
void Login();

// --- Utility Functions ---

vector<string> SplitString(string S1, string Delim)
{

    vector<string> vString;

    short pos = 0;
    string sWord; // define a string variable  

    // use find() function to get the position of the delimiters  
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos); // store the word   
        if (sWord != "")
        {
            vString.push_back(sWord);
        }

        S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
    }

    if (S1 != "")
    {
        vString.push_back(S1); // it adds last word of the string.
    }

    return vString;

}

sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{

    sClient Client;
    vector<string> vClientData;

    vClientData = SplitString(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);//cast string to double


    return Client;

}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{

    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);

    return stClientRecord;

}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{

    vector <sClient> vClients;

    fstream MyFile;
    MyFile.open(FileName, ios::in);//read Mode

    if (MyFile.is_open())
    {

        string Line;
        sClient Client;

        while (getline(MyFile, Line))
        {

            Client = ConvertLinetoRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }


            vClients.push_back(Client);
        }

        MyFile.close();

    }

    return false;


}

sClient ReadNewClient()
{
    sClient Client;

    cout << "Enter Account Number? ";

    // Usage of std::ws will extract allthe whitespace character
    getline(cin >> ws, Client.AccountNumber);

    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
    {
        cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number? ";
        getline(cin >> ws, Client.AccountNumber);
    }


    cout << "Enter PinCode? ";
    getline(cin, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone? ";
    getline(cin, Client.Phone);

    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;

    return Client;

}

vector <sClient> LoadCleintsDataFromFile(string FileName)
{

    vector <sClient> vClients;

    fstream MyFile;
    MyFile.open(FileName, ios::in);//read Mode

    if (MyFile.is_open())
    {

        string Line;
        sClient Client;

        while (getline(MyFile, Line))
        {

            Client = ConvertLinetoRecord(Line);

            vClients.push_back(Client);
        }

        MyFile.close();

    }

    return vClients;

}

void PrintClientRecordLine(sClient Client)
{

    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;

}

void PrintClientRecordBalanceLine(sClient Client)
{

    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.AccountBalance;

}

void ShowAllClientsScreen()
{


    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System!";
    else

        for (sClient Client : vClients)
        {

            PrintClientRecordLine(Client);
            cout << endl;
        }

    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

}

void ShowTotalBalances()
{

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    double TotalBalances = 0;

    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System!";
    else

        for (sClient Client : vClients)
        {

            PrintClientRecordBalanceLine(Client);
            TotalBalances += Client.AccountBalance;

            cout << endl;
        }

    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "\t\t\t\t\t   Total Balances = " << TotalBalances;

}

void PrintClientCard(sClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "-----------------------------------";
    cout << "\nAccout Number: " << Client.AccountNumber;
    cout << "\nPin Code     : " << Client.PinCode;
    cout << "\nName         : " << Client.Name;
    cout << "\nPhone        : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.AccountBalance;
    cout << "\n-----------------------------------\n";

}

bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{

    for (sClient C : vClients)
    {

        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }

    }
    return false;

}

sClient ChangeClientRecord(string AccountNumber)
{
    sClient Client;

    Client.AccountNumber = AccountNumber;

    cout << "\n\nEnter PinCode? ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone? ";
    getline(cin, Client.Phone);

    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;

    return Client;

}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{

    for (sClient& C : vClients)
    {

        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }

    }

    return false;

}

vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{

    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite

    string DataLine;

    if (MyFile.is_open())
    {

        for (sClient C : vClients)
        {

            if (C.MarkForDelete == false)
            {
                //we only write records that are not marked for delete.  
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;

            }

        }

        MyFile.close();

    }

    return vClients;

}

void AddDataLineToFile(string FileName, string  stDataLine)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {

        MyFile << stDataLine << endl;

        MyFile.close();
    }

}

void AddNewClient()
{
    sClient Client;
    Client = ReadNewClient();
    AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));

}

void AddNewClients()
{
    char AddMore = 'Y';
    do
    {
        //system("cls");
        cout << "Adding New Client:\n\n";

        AddNewClient();
        cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";


        cin >> AddMore;

    } while (toupper(AddMore) == 'Y');

}

bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{

    sClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {

        PrintClientCard(Client);

        cout << "\n\nAre you sure you want delete this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveCleintsDataToFile(ClientsFileName, vClients);

            //Refresh Clients 
            vClients = LoadCleintsDataFromFile(ClientsFileName);

            cout << "\n\nClient Deleted Successfully.";
            return true;
        }

    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }

}

bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{

    sClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {

        PrintClientCard(Client);
        cout << "\n\nAre you sure you want update this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {

            for (sClient& C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }

            }

            SaveCleintsDataToFile(ClientsFileName, vClients);

            cout << "\n\nClient Updated Successfully.";
            return true;
        }

    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }

}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <sClient>& vClients)
{


    char Answer = 'n';


    cout << "\n\nAre you sure you want perfrom this transaction? y/n ? ";
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {

        for (sClient& C : vClients)
        {
            if (C.AccountNumber == AccountNumber)
            {
                C.AccountBalance += Amount;
                SaveCleintsDataToFile(ClientsFileName, vClients);
                cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;

                return true;
            }

        }


        return false;
    }

}

string ReadClientAccountNumber()
{
    string AccountNumber = "";

    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;

}

void ShowDeleteClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n-----------------------------------\n";

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);

}

void ShowUpdateClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n-----------------------------------\n";

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);

}

void ShowAddNewClientsScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tAdd New Clients Screen";
    cout << "\n-----------------------------------\n";

    AddNewClients();

}

void ShowFindClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-----------------------------------\n";

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    sClient Client;
    string AccountNumber = ReadClientAccountNumber();
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
        PrintClientCard(Client);
    else
        cout << "\nClient with Account Number[" << AccountNumber << "] is not found!";

}

void ShowEndScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tProgram Ends :-)";
    cout << "\n-----------------------------------\n";

}

void ShowDepositScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDeposit Screen";
    cout << "\n-----------------------------------\n";


    sClient Client;

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();


    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadClientAccountNumber();
    }


    PrintClientCard(Client);

    double Amount = 0;
    cout << "\nPlease enter deposit amount? ";
    cin >> Amount;

    DepositBalanceToClientByAccountNumber(AccountNumber, Amount, vClients);

}

void ShowWithDrawScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tWithdraw Screen";
    cout << "\n-----------------------------------\n";

    sClient Client;

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();


    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadClientAccountNumber();
    }

    PrintClientCard(Client);

    double Amount = 0;
    cout << "\nPlease enter withdraw amount? ";
    cin >> Amount;

    //Validate that the amount does not exceeds the balance
    while (Amount > Client.AccountBalance)
    {
        cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;
        cout << "Please enter another amount? ";
        cin >> Amount;
    }

    DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);

}

void ShowTotalBalancesScreen()
{

    ShowTotalBalances();

}

void GoBackToMainMenue()
{
    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    ShowMainMenue();

}

void GoBackToTransactionsMenue()
{
    cout << "\n\nPress any key to go back to Transactions Menue...";
    system("pause>0");
    ShowTransactionsMenue();

}

short ReadTransactionsMenueOption()
{
    cout << "Choose what do you want to do? [1 to 4]? ";
    short Choice = 0;
    cin >> Choice;

    return Choice;
}

void PerfromTranactionsMenueOption(enTransactionsMenueOptions TransactionMenueOption)
{
    switch (TransactionMenueOption)
    {
    case enTransactionsMenueOptions::eDeposit:
    {
        system("cls");
        ShowDepositScreen();
        GoBackToTransactionsMenue();
        break;
    }

    case enTransactionsMenueOptions::eWithdraw:
    {
        system("cls");
        ShowWithDrawScreen();
        GoBackToTransactionsMenue();
        break;
    }


    case enTransactionsMenueOptions::eShowTotalBalance:
    {
        system("cls");
        ShowTotalBalancesScreen();
        GoBackToTransactionsMenue();
        break;
    }


    case enTransactionsMenueOptions::eShowMainMenue:
    {

        ShowMainMenue();

    }
    }

}

void ShowTransactionsMenue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tTransactions Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Withdraw.\n";
    cout << "\t[3] Total Balances.\n";
    cout << "\t[4] Main Menue.\n";
    cout << "===========================================\n";
    PerfromTranactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
}

short ReadMainMenueOption()
{
    cout << "Choose what do you want to do? [1 to 7]? ";
    short Choice = 0;
    cin >> Choice;

    return Choice;
}

void ShowAccessDeniedMessage()
{
    cout << "\n------------------------------------";
    cout << "\nAccess Denied,";
    cout << "\nYou don't Have Permission To Do This,";
    cout << "\nPlease Contact Your Admin.";
    cout << "\n------------------------------------\n";
}

bool CheckAccessPermission(enUserPermissions Permission)
{
    if (CurrentUser.Permisions == enUserPermissions::eAll)
        return true;

    return (CurrentUser.Permisions & Permission) == Permission;
}

bool FindUserByUsernameAndPassword(string Username, short Password, sUser& User)
{
    vector<sUser> vUsers = LoadUsersDateFromFile(UsersFileName);
    for (sUser U : vUsers)
    {
        if (U.Name == Username && U.Password == Password)
        {
            User = U;
            return true;
        }
    }
    return false;
}

void Login()
{
    bool LoginFailed = false;
    string Username;
    short Password;

    do
    {
        system("cls");
        cout << "===========================================\n";
        cout << "\t\tLogin Screen\n";
        cout << "===========================================\n";

        if (LoginFailed)
        {
            cout << "Invalid Username/Password!\n";
        }

        cout << "Enter Username? ";
        cin >> Username;

        cout << "Enter Password? ";
        cin >> Password;

        LoginFailed = !FindUserByUsernameAndPassword(Username, Password, CurrentUser);

    } while (LoginFailed);

    ShowMainMenue();
}

void PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMainMenueOptions::eListClients:
    {
        system("cls");
        if (!CheckAccessPermission(enUserPermissions::eUserListClients))
        {
            ShowAccessDeniedMessage();
        }
        else
        {
            ShowAllClientsScreen();
        }
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eAddNewClient:
    {
        system("cls");
        if (!CheckAccessPermission(enUserPermissions::eUserAddNewClient))
        {
            ShowAccessDeniedMessage();
        }
        else
        {
            ShowAddNewClientsScreen();
        }
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eDeleteClient:
    {
        system("cls");
        if (!CheckAccessPermission(enUserPermissions::eUserDeleteClient))
        {
            ShowAccessDeniedMessage();
        }
        else
        {
            ShowDeleteClientScreen();
        }
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eUpdateClient:
    {
        system("cls");
        if (!CheckAccessPermission(enUserPermissions::eUserUpdateClient))
        {
            ShowAccessDeniedMessage();
        }
        else
        {
            ShowUpdateClientScreen();
        }
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eFindClient:
    {
        system("cls");
        if (!CheckAccessPermission(enUserPermissions::eUserFindClient))
        {
            ShowAccessDeniedMessage();
        }
        else
        {
            ShowFindClientScreen();
        }
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eShowTransactionsMenue:
    {
        system("cls");
        if (!CheckAccessPermission(enUserPermissions::eUserTransactions))
        {
            ShowAccessDeniedMessage();
            GoBackToMainMenue();
        }
        else
        {
            ShowTransactionsMenue();
        }
        break;
    }
    case enMainMenueOptions::eManageUsersOpt:
    {
        system("cls");
        if (!CheckAccessPermission(enUserPermissions::eUserManageUsers))
        {
            ShowAccessDeniedMessage();
            GoBackToMainMenue();
        }
        else
        {
            ShowMangeUsersMenue();
        }
        break;
    }
    case enMainMenueOptions::eExit:
    {
        system("cls");
        // Logging out takes you back to the login screen
        Login();
        break;
    }
    }
}

void ShowMainMenue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tMain Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transactions.\n";
    cout << "\t[7] Manage Users. \n";
    cout << "\t[8] Exit.\n";
    cout << "===========================================\n";
    PerfromMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}
//---------------------------------------------------------------------------//
//User Interactions and tools
string ConvertUserRecordToLine(sUser User, string Seperator = "#//#")
{
    string stUserRecord = "";
    stUserRecord += User.Name+Seperator;
    stUserRecord += to_string(User.Password) + Seperator;
    stUserRecord += to_string(User.Permisions);
    return stUserRecord;
}

sUser ConvertUserLinetoRecord(string Line, string Seperator = "#//#")
{
    sUser User;
    vector<string> vUser;

    vUser = SplitString(Line, Seperator);

    User.Name = vUser[0];
    User.Password = stoi (vUser[1]);
    User.Permisions = stoi(vUser[2]);

    return User;
}

bool UserExistsByUserName(string FileName, string UserName)
{
    string Line;

    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        while (getline(MyFile, Line))
        {
            sUser User = ConvertUserLinetoRecord(Line);
            if (User.Name == UserName)
            {
                MyFile.close();
                return true;
            }
        }
        MyFile.close();
    }
    return false;
}

vector <sUser> LoadUsersDateFromFile(string FileName)
{
    vector <sUser> vUsers;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        string Line;
        sUser sUser;
        while (getline(MyFile, Line))
        {
            sUser = ConvertUserLinetoRecord(Line);
            vUsers.push_back(sUser);
        }
        MyFile.close();
    }
    return vUsers;
}

vector <sUser> SaveUserDateToFile(string FileName, vector <sUser> vUser)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    string DateLine;
    if(MyFile.is_open())
    {
        for (sUser U : vUser)
        {
            if (U.MarkUserForDelete == false)
            {
                DateLine = ConvertUserRecordToLine(U);
                MyFile << DateLine << endl;
            }
        }
        MyFile.close();
    }
    return vUser;
}

bool FindUserByUserName(string UserName,vector<sUser>vUser, sUser& User)
{
    for (sUser U : vUser)
    {
        if (U.Name == UserName)
        {
            User = U;
            return true;
        }
    }
    return false;
}

void PrintUserRecordLine(sUser User)
{
    cout << "| " << setw(15) << left << User.Name;
    cout << "| " << setw(10) << left << User.Password;
    cout << "| " << setw(10) << left << User.Permisions;
}

void PrintUserCard(sUser User)
{
    cout << "\nThe following are the User details:\n";
    cout << "-----------------------------------";
    cout << "\nUser Name: " << User.Name;
    cout << "\nUser Password     : " << User.Password;
    cout << "\nUser Permissions         : " << User.Permisions;
    cout << "\n-----------------------------------\n";

}

short ReadPermissionsToSet()
{
    short Permissions = 0;
    char Answer = 'n';

    cout << "\nDo you want to give full access? y/n? ";
    cin >> Answer;
    if (tolower(Answer) == 'y')
        return enUserPermissions::eAll;

    cout << "\nDo you want to give access to:\n";

    cout << "\nShow Client List? y/n? ";
    cin >> Answer;
    if (tolower(Answer) == 'y')
        Permissions |= enUserPermissions::eUserListClients;
    cout << "\nAdd New Client? y/n? ";
    cin >> Answer;
    if (tolower(Answer) == 'y')
        Permissions |= enUserPermissions::eUserAddNewClient;
    cout << "\nAdd Delete Client? y/n? ";
    cin >> Answer;
    if (tolower(Answer) == 'y')
        Permissions |= enUserPermissions::eUserDeleteClient;
    cout << "\nAdd Update Client? y/n? ";
    cin >> Answer;
    if (tolower(Answer) == 'y')
        Permissions |= enUserPermissions::eUserUpdateClient;
    cout << "\nAdd Find Client? y/n? ";
    cin >> Answer;
    if (tolower(Answer) == 'y')
        Permissions |= enUserPermissions::eUserFindClient;
    cout << "\nAdd Transactions? y/n? ";
    cin >> Answer;
    if (tolower(Answer) == 'y')
        Permissions |= enUserPermissions::eUserTransactions;
    cout << "\nAdd Mange Users? y/n? ";
    cin >> Answer;
    if (tolower(Answer) == 'y')
        Permissions |= enUserPermissions::eUserManageUsers;

    return Permissions;
}

sUser ReadNewUser()
{
    sUser User;
    cout << "Please Enter the user's Name: \n";

    getline(cin >> ws, User.Name);
    while (UserExistsByUserName(UsersFileName, User.Name))
    {
        cout << "User Name [ " << User.Name << " ]" << "Already Exists" << endl;
        cout << "Pleae Enter a valid User Name?";
        getline(cin >> ws, User.Name);
    }

    cout << "Please Enter The Password?" << endl;
    cin >> User.Password;

    User.Permisions = ReadPermissionsToSet();

    return User;
}

void AddNewUser()
{
    sUser User = ReadNewUser();
    AddDataLineToFile(UsersFileName, ConvertUserRecordToLine(User));
}

void AddNewUsers()
{
    char AddMore = 'Y';
    do
    {
        system("cls");
        cout << "Adding New User:\n\n";

        AddNewUser();
        cout << "\User Added Successfully, do you want to add more clients? Y/N? ";


        cin >> AddMore;

    } while (toupper(AddMore) == 'Y');

}

bool MarkUserForDeleteByUserName(string UserName, vector<sUser>& vUser)
{
    for (sUser U : vUser)
    {
        if (U.Name == UserName)
        {
            U.MarkUserForDelete = true;
            return true;
        }
    }
    return false;
}

bool DeleteUserByUserName(string UserName, vector <sUser>& vUser)
{
    sUser User;
    char Answer = 'n';
    if (FindUserByUserName(UserName, vUser, User))
    {
        PrintUserCard(User);
        cout << "\n\nAre you sure you want delete this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkUserForDeleteByUserName(UserName, vUser);
            SaveUserDateToFile(UsersFileName, vUser);

            //Refresh Clients 
            vUser = LoadUsersDateFromFile(UsersFileName);

            cout << "\n\User Deleted Successfully.";
            return true;
        }

    }
    else
    {
        cout << "\User with User Name (" << User.Name << ") is Not Found!";
        return false;
    }

}

sUser ChangeUserRecord(string UserName)
{
    sUser User;

    User.Name = UserName;

    cout << "\n\nEnter PassWord? ";
    cin >> User.Password;

    cout << "Enter Permissions? ";
    User.Permisions = ReadPermissionsToSet();

    return User;

}

bool UpdateUserByUserName(string UserName, vector <sUser>& vUser)
{
    sUser User;
    char Answer = 'n';

    if (FindUserByUserName(UserName, vUser, User))
    {

        PrintUserCard(User);
        cout << "\n\nAre you sure you want update this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {

            for (sUser& C : vUser)
            {
                if (C.Name == UserName)
                {
                    C = ChangeUserRecord(UserName);
                    break;
                }

            }

            SaveUserDateToFile(UsersFileName, vUser);

            cout << "\n\User Updated Successfully.";
            return true;
        }

    }
    else
    {
        cout << "\User with Account Number (" << UserName << ") is Not Found!";
        return false;
    }

}

string ReadUserName()
{
    string UserName = "";

    cout << "\nPlease enter UserName? ";
    cin >> UserName;
    return UserName;

}

void ShowAllUsersScreen()
{


    vector <sUser> vUsers = LoadUsersDateFromFile(UsersFileName);

    cout << "\n\t\t\t\t\Users List (" << vUsers.size() << ") Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    cout << "| " << left << setw(15) << "User Name";
    cout << "| " << left << setw(10) << "Password";
    cout << "| " << left << setw(40) << "Permission";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    if (vUsers.size() == 0)
        cout << "\t\t\t\tNo Users Available In the System!";
    else

        for (sUser User : vUsers)
        {

            PrintUserRecordLine(User);
            cout << endl;
        }

    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

}

void ShowDeleteUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDelete User Screen";
    cout << "\n-----------------------------------\n";

    vector <sUser> vUser = LoadUsersDateFromFile(UsersFileName);
    string UserName = ReadUserName();
    DeleteUserByUserName(UserName, vUser);

}

void ShowUpdateUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate User Info Screen";
    cout << "\n-----------------------------------\n";

    vector <sUser> vUser = LoadUsersDateFromFile(UsersFileName);
    string UserName = ReadUserName();
    UpdateUserByUserName(UserName, vUser);
}

void ShowAddNewUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tAdd New User Screen";
    cout << "\n-----------------------------------\n";

    AddNewUsers();

}

void ShowFindUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tFind User Screen";
    cout << "\n-----------------------------------\n";

    vector <sUser> vUsers = LoadUsersDateFromFile(UsersFileName);
    sUser User;
    string UserName = ReadUserName();
    if (FindUserByUserName(UserName, vUsers, User))
        PrintUserCard(User);
    else
        cout << "\User with User Name [" << UserName << "] is not found!";

}

void GoBackToMangeUsersMenue()
{
    cout << "\n\nPress any key to go back to Mange Users Menue...";
    system("pause>0");
    ShowMangeUsersMenue();

}

short ReadMangeUsersMenueOption()
{
    cout << "Choose what do you want to do? [1 to 4]? ";
    short Choice = 0;
    cin >> Choice;

    return Choice;
}

void PerfromMangeUsersMenueOption(enManegeUsers MangeUsers)
{
    switch (MangeUsers)
    {
    case enManegeUsers::enListUsers:
    {
        system("cls");
        ShowAllUsersScreen();
        GoBackToMangeUsersMenue();
        break;
    }

    case enManegeUsers::enAddNewUsers:
    {
        system("cls");
        ShowAddNewUserScreen();
        GoBackToMangeUsersMenue();
        break;
    }

    case enManegeUsers::enDeleteUser:
    {
        system("cls");
        ShowDeleteUserScreen();
        GoBackToMangeUsersMenue();
        break;
    }
    case enManegeUsers::enUpdateUser:
    {
        system("cls");
        ShowUpdateClientScreen();
        GoBackToMangeUsersMenue();
        break;
    }
    case enManegeUsers::enFindUser:
    {
        system("cls");
        ShowFindUserScreen();
        GoBackToMangeUsersMenue();
        break;
    }

    case enManegeUsers::enMainMenu:
    {

        ShowMainMenue();

    }
    }

}

void ShowMangeUsersMenue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\tMange Users Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] List Users.\n";
    cout << "\t[2] Add New Users.\n";
    cout << "\t[3] Delete Users.\n";
    cout << "\t[4] Update Users. \n";
    cout << "\t[5] Find Users.\n";
    cout << "\t[6] Main Menue.\n";
    cout << "===========================================\n";
    PerfromMangeUsersMenueOption((enManegeUsers)ReadMangeUsersMenueOption());
}

bool CheckAccessPermission(enUserPermissions Permission, short UserPermissions)
{
    if (UserPermissions == enUserPermissions::eAll)
        return true;

    return (UserPermissions & Permission) == Permission;
}

int main()
{
    while (true)
    {
        Login();
    }
    return 0;
}