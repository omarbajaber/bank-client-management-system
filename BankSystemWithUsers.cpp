/*
 * ============================================================
 *  Bank Client Management System (with User Accounts & Permissions)
 * ============================================================
 *  A console-based C++ application for managing bank clients,
 *  their transactions, and system users with role-based
 *  permissions.
 *
 *  Features:
 *    - Login system with username/password authentication
 *    - Permission-based access control (bit-flag permissions)
 *    - Add, update, delete, and search clients
 *    - Deposit and withdraw funds
 *    - View total balances across all clients
 *    - Manage system users (add, update, delete, find)
 *
 *  Data is stored in flat text files using a custom delimiter
 *  ("#//#") to separate fields.
 * ============================================================
 */

#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <fstream>

using namespace std;

// ============================================================
//  Constants & Types
// ============================================================
const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";

enum enMainMenuOptions
{
    ShowList = 1,
    AddClient = 2,
    DeleteClient = 3,
    UpdateClient = 4,
    FindClient = 5,
    Transactions = 6,
    ManageUsers = 7,
    Logout = 8
};

enum enTransactionMenuOptions
{
    Deposit = 1,
    Withdraw = 2,
    TotalBalances = 3,
    BackToMainMenu = 4
};

enum enManageUserMenuOptions
{
    eShowUsersList = 1,
    eAddNewUser = 2,
    eDeleteUser = 3,
    eUpdateUser = 4,
    eFindUser = 5,
    eMainMenu = 6
};

enum enPermissions
{
    epAll = -1,
    epShowClients = 1,
    epAddClients = 2,
    epDeleteClients = 4,
    epUpdateClients = 8,
    epFindClients = 16,
    epTransaction = 32,
    epManageUsers = 64
};

struct sUser
{
    string Username = "";
    string Password = "";
    short Permissions = 0;
    bool MarkForDelete = false;
};

struct sClient
{
    string AccountNumber = "";
    string PinCode = "";
    string Name = "";
    string Phone = "";
    double Balance = 0;
    bool MarkForDelete = false;
};

sUser CurrentUser;

// ============================================================
//  Forward Declarations
// ============================================================
void ShowMainMenu();
void ShowTransactionMenu();
void GoBackToMainMenu();
void GoBackToTransactionMenu();
void GoBackToManageUsersMenu();
void ShowManageUsersMenu();
void AccessDeniedMessage();
void Login();

string ConvertRecordToLine(sClient Client, string Seperator = "#//#");
string ConvertUserRecordToLine(sUser User, string Seperator = "#//#");

vector<sClient> LoadClientsDataFromFile(string FileName);
vector<sUser> LoadUsersDataFromFile(string FileName);

bool CheckAccessPermission(enPermissions Permission);
bool LoadUserInfo(string Username, string Password);

// ============================================================
//  String / Record Helpers
// ============================================================
vector<string> Split(string Text, string Delimiter)
{
    vector<string> vWords;
    string Word;
    short Pos = 0;

    while ((Pos = Text.find(Delimiter)) != string::npos)
    {
        Word = Text.substr(0, Pos);
        if (Word != "")
            vWords.push_back(Word);
        Text.erase(0, Pos + Delimiter.length());
    }
    if (Text != "")
        vWords.push_back(Text);

    return vWords;
}

sClient ConvertLineToRecord(string Line, string Seperator = "#//#")
{
    sClient Client;
    vector<string> vClientData = Split(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.Balance = stod(vClientData[4]); // cast string to double

    return Client;
}

string ConvertRecordToLine(sClient Client, string Seperator)
{
    string Record = "";
    Record += Client.AccountNumber + Seperator;
    Record += Client.PinCode + Seperator;
    Record += Client.Name + Seperator;
    Record += Client.Phone + Seperator;
    Record += to_string(Client.Balance);

    return Record;
}

sUser ConvertUserLineToRecord(string Line, string Seperator = "#//#")
{
    sUser User;
    vector<string> vUsersData = Split(Line, Seperator);

    User.Username = vUsersData[0];
    User.Password = vUsersData[1];
    User.Permissions = stoi(vUsersData[2]);

    return User;
}

string ConvertUserRecordToLine(sUser User, string Seperator)
{
    string Record = "";
    Record += User.Username + Seperator;
    Record += User.Password + Seperator;
    Record += to_string(User.Permissions);

    return Record;
}

// ============================================================
//  File I/O - Clients
// ============================================================
vector<sClient> LoadClientsDataFromFile(string FileName)
{
    vector<sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in); // read mode

    if (MyFile.is_open())
    {
        string Line;

        while (getline(MyFile, Line))
        {
            if (Line.empty())
                continue;

            vClients.push_back(ConvertLineToRecord(Line));
        }
        MyFile.close();
    }

    return vClients;
}

void AppendClientToFile(string FileName, string Line)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << Line << endl;
        MyFile.close();
    }
}

vector<sClient> SaveClientsDataToFile(string FileName, vector<sClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out); // overwrite

    if (MyFile.is_open())
    {
        for (sClient Client : vClients)
        {
            // Only persist records that are not marked for deletion
            if (!Client.MarkForDelete)
                MyFile << ConvertRecordToLine(Client) << endl;
        }
        MyFile.close();
    }

    return vClients;
}

// ============================================================
//  File I/O - Users
// ============================================================
vector<sUser> LoadUsersDataFromFile(string FileName)
{
    vector<sUser> vUsers;
    fstream MyFile;
    MyFile.open(FileName, ios::in); // read mode

    if (MyFile.is_open())
    {
        string Line;

        while (getline(MyFile, Line))
        {
            if (Line.empty())
                continue;

            vUsers.push_back(ConvertUserLineToRecord(Line));
        }
        MyFile.close();
    }

    return vUsers;
}

void AppendUserToFile(string FileName, string Line)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << Line << endl;
        MyFile.close();
    }
}

vector<sUser> SaveUsersDataToFile(string FileName, vector<sUser> vUsers)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out); // overwrite

    if (MyFile.is_open())
    {
        for (sUser User : vUsers)
        {
            if (!User.MarkForDelete)
                MyFile << ConvertUserRecordToLine(User) << endl;
        }
        MyFile.close();
    }

    return vUsers;
}

// ============================================================
//  Client Lookup
// ============================================================
bool FindClientByAccountNumber(string AccountNumber, sClient& Client, vector<sClient> vClients)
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

bool ClientExistsByAccountNumber(string FileName, string AccountNumber)
{
    vector<sClient> vClients = LoadClientsDataFromFile(FileName);

    for (sClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
            return true;
    }
    return false;
}

// ============================================================
//  User Lookup
// ============================================================
bool FindUserByUsername(string Username, sUser& User, vector<sUser> vUsers)
{
    for (sUser C : vUsers)
    {
        if (C.Username == Username)
        {
            User = C;
            return true;
        }
    }
    return false;
}

bool FindUserByUsernameAndPassword(string Username, string Password, sUser& User)
{
    vector<sUser> vUsers = LoadUsersDataFromFile(UsersFileName);

    for (sUser C : vUsers)
    {
        if (C.Username == Username && C.Password == Password)
        {
            User = C;
            return true;
        }
    }
    return false;
}

bool UserExistsByUsername(string FileName, string Username)
{
    vector<sUser> vUsers = LoadUsersDataFromFile(FileName);

    for (sUser& U : vUsers)
    {
        if (U.Username == Username)
            return true;
    }
    return false;
}

// ============================================================
//  Permissions
// ============================================================
bool CheckAccessPermission(enPermissions Permission)
{
    if (CurrentUser.Permissions == epAll)
        return true;
    if ((CurrentUser.Permissions & Permission) == Permission)
        return true;
    return false;
}

void AccessDeniedMessage()
{
    cout << "\nYou do not have permission, contact your administrator\n";
}

bool LoadUserInfo(string Username, string Password)
{
    return FindUserByUsernameAndPassword(Username, Password, CurrentUser);
}

// ============================================================
//  Console Input Helpers - Clients
// ============================================================
string ReadAccountNumber()
{
    string AccountNumber = "";
    cout << "\nPlease enter Account Number? ";
    cin >> AccountNumber;
    return AccountNumber;
}

sClient ReadNewClient()
{
    sClient Client;

    cout << "Enter Account Number? ";
    getline(cin >> ws, Client.AccountNumber);

    while (ClientExistsByAccountNumber(ClientsFileName, Client.AccountNumber))
    {
        cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number? ";
        getline(cin >> ws, Client.AccountNumber);
    }

    cout << "Enter PinCode? ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter Account Balance? ";
    cin >> Client.Balance;

    return Client;
}

sClient ChangeClientRecord(string AccountNumber)
{
    sClient Client;
    Client.AccountNumber = AccountNumber;

    cout << "Enter PinCode? ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter Account Balance? ";
    cin >> Client.Balance;

    return Client;
}

double ReadDepositAmount()
{
    double Amount = 0;
    cout << "Enter deposit amount: ";
    cin >> Amount;

    while (Amount < 0)
    {
        cout << "Amount must be greater than 0. Enter deposit amount: ";
        cin >> Amount;
    }
    return Amount;
}

double ReadWithdrawAmount()
{
    double Amount = 0;
    cout << "Enter withdraw amount: ";
    cin >> Amount;

    while (Amount < 0)
    {
        cout << "Amount must be greater than 0. Enter withdraw amount: ";
        cin >> Amount;
    }
    return Amount;
}

bool ConfirmTransaction()
{
    char Answer = 'n';
    cout << "Are you sure you want to perform this transaction? [Y/N] ";
    cin >> Answer;
    return tolower(Answer) == 'y';
}

// ============================================================
//  Console Input Helpers - Users
// ============================================================
string ReadUsername()
{
    string Username = "";
    cout << "\nPlease enter Username? ";
    getline(cin >> ws, Username);
    return Username;
}

void ReadUsernameAndPassword(string& Username, string& Password)
{
    cout << "Please enter Username? ";
    getline(cin >> ws, Username);
    cout << "Please enter Password? ";
    getline(cin, Password);
}

short ReadPermissionToSet()
{
    short Permissions = 0;
    char c = 'y';

    cout << "Do you want to give full access to this user? [Y/N] ";
    cin >> c;
    if (tolower(c) == 'y')
    {
        Permissions = epAll;
        return Permissions;
    }

    cout << "Do you want to give user access to show Clients List? [Y/N] ";
    cin >> c;
    if (tolower(c) == 'y')
        Permissions += epShowClients;

    cout << "Do you want to give user access to add Clients? [Y/N] ";
    cin >> c;
    if (tolower(c) == 'y')
        Permissions += epAddClients;

    cout << "Do you want to give user access to Delete Clients? [Y/N] ";
    cin >> c;
    if (tolower(c) == 'y')
        Permissions += epDeleteClients;

    cout << "Do you want to give user access to update Clients List? [Y/N] ";
    cin >> c;
    if (tolower(c) == 'y')
        Permissions += epUpdateClients;

    cout << "Do you want to give user access to Search for Client? [Y/N] ";
    cin >> c;
    if (tolower(c) == 'y')
        Permissions += epFindClients;

    cout << "Do you want to give user access to make transactions? [Y/N] ";
    cin >> c;
    if (tolower(c) == 'y')
        Permissions += epTransaction;

    cout << "Do you want to give user access to Manage Users? [Y/N] ";
    cin >> c;
    if (tolower(c) == 'y')
        Permissions += epManageUsers;

    return Permissions;
}

sUser ReadNewUser()
{
    sUser User;

    cout << "Enter Username? ";
    getline(cin >> ws, User.Username);

    while (UserExistsByUsername(UsersFileName, User.Username))
    {
        cout << "\nUser with [" << User.Username << "] already exists, Enter another Username? ";
        getline(cin >> ws, User.Username);
    }

    cout << "Enter Password? ";
    getline(cin >> ws, User.Password);

    User.Permissions = ReadPermissionToSet();

    return User;
}

sUser ChangeUserRecord(string Username)
{
    sUser User;
    User.Username = Username;

    cout << "Enter Password? ";
    getline(cin >> ws, User.Password);

    User.Permissions = ReadPermissionToSet();

    return User;
}

// ============================================================
//  Print Helpers - Clients
// ============================================================
void PrintClientCard(sClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "-----------------------------------";
    cout << "\nAccount Number : " << Client.AccountNumber;
    cout << "\nPin Code       : " << Client.PinCode;
    cout << "\nName           : " << Client.Name;
    cout << "\nPhone          : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.Balance;
    cout << "\n-----------------------------------\n";
}

void PrintClientsList(vector<sClient> vClients)
{
    cout << "\n\t\t\tClients List (" << vClients.size() << ")\n";
    cout << "-----------------------------------------------------------------------------------\n";
    cout << "|" << setw(15) << left << "Account Number"
        << "|" << setw(10) << left << "Pin Code"
        << "|" << setw(30) << left << "Name"
        << "|" << setw(15) << left << "Phone"
        << "|" << setw(10) << left << "Balance" << endl;
    cout << "-----------------------------------------------------------------------------------\n";

    if (vClients.empty())
    {
        cout << "\t\t\tNo Clients Available In the System!\n";
        return;
    }

    for (sClient Client : vClients)
    {
        cout << "|" << setw(15) << left << Client.AccountNumber
            << "|" << setw(10) << left << Client.PinCode
            << "|" << setw(30) << left << Client.Name
            << "|" << setw(15) << left << Client.Phone
            << "|" << setw(10) << left << Client.Balance << endl;
    }
}

void PrintBalancesList(vector<sClient> vClients)
{
    cout << "\n\t\t\tBalances List (" << vClients.size() << ")\n";
    cout << "-----------------------------------------------------------------------------------\n";
    cout << "|" << setw(15) << left << "Account Number"
        << "|" << setw(30) << left << "Name"
        << "|" << setw(10) << left << "Balance" << endl;
    cout << "-----------------------------------------------------------------------------------\n";

    double TotalBalance = 0;

    if (vClients.empty())
    {
        cout << "\t\t\tNo Clients Available In the System!\n";
        return;
    }

    for (sClient Client : vClients)
    {
        cout << "|" << setw(15) << left << Client.AccountNumber
            << "|" << setw(30) << left << Client.Name
            << "|" << setw(10) << left << Client.Balance << endl;
        TotalBalance += Client.Balance;
    }

    cout << "-----------------------------------------------------------------------------------\n";
    cout << "\t\t\tTotal Balances = " << TotalBalance << endl;
}

// ============================================================
//  Print Helpers - Users
// ============================================================
void PrintUserCard(sUser User)
{
    cout << "\nThe following are the User details:\n";
    cout << "-----------------------------------";
    cout << "\nUsername  : " << User.Username;
    cout << "\nPassword  : " << User.Password;
    cout << "\nPermission: " << User.Permissions;
    cout << "\n-----------------------------------\n";
}

void PrintUsersList(vector<sUser> vUsers)
{
    cout << "\n\t\t\tUsers List (" << vUsers.size() << ")\n";
    cout << "-----------------------------------------------------------------------------------\n";
    cout << "|" << setw(15) << left << "UserName"
        << "|" << setw(10) << left << "Password"
        << "|" << setw(30) << left << "Permission"
        << endl;
    cout << "-----------------------------------------------------------------------------------\n";

    if (vUsers.empty())
    {
        cout << "\t\t\tNo Users Available In the System!\n";
        return;
    }

    for (sUser User : vUsers)
    {
        cout << "|" << setw(15) << left << User.Username
            << "|" << setw(10) << left << User.Password
            << "|" << setw(30) << left << User.Permissions
            << endl;
    }
}

// ============================================================
//  Client Operations (Add / Delete / Update)
// ============================================================
void AddNewClient()
{
    sClient Client = ReadNewClient();
    AppendClientToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddNewClients()
{
    char AddAgain = 'y';
    do
    {
        cout << "Adding New Client:\n\n";
        AddNewClient();
        cout << "\nClient Added Successfully. Do you want to add another? [Y/N] ";
        cin >> AddAgain;

    } while (tolower(AddAgain) == 'y');
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<sClient>& vClients)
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

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
    sClient Client;
    char Answer = 'n';

    if (!FindClientByAccountNumber(AccountNumber, Client, vClients))
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }

    PrintClientCard(Client);
    cout << "\n\nAre you sure you want to delete this client? [Y/N] ";
    cin >> Answer;

    if (tolower(Answer) != 'y')
        return false;

    MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
    SaveClientsDataToFile(ClientsFileName, vClients);
    vClients = LoadClientsDataFromFile(ClientsFileName); // refresh in-memory list

    cout << "\n\nClient Deleted Successfully.";
    return true;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
    sClient Client;
    char Answer = 'n';

    if (!FindClientByAccountNumber(AccountNumber, Client, vClients))
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }

    PrintClientCard(Client);
    cout << "\n\nAre you sure you want to update this client? [Y/N] ";
    cin >> Answer;

    if (tolower(Answer) != 'y')
        return false;

    for (sClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C = ChangeClientRecord(AccountNumber);
            break;
        }
    }

    SaveClientsDataToFile(ClientsFileName, vClients);
    cout << "\n\nClient Updated Successfully.";
    return true;
}

// ============================================================
//  User Operations (Add / Delete / Update)
// ============================================================
void AddNewUser()
{
    sUser User = ReadNewUser();
    AppendUserToFile(UsersFileName, ConvertUserRecordToLine(User));
}

void AddNewUsers()
{
    char AddAgain = 'y';
    do
    {
        cout << "Adding New User:\n\n";
        AddNewUser();
        cout << "\nUser Added Successfully. Do you want to add another? [Y/N] ";
        cin >> AddAgain;

    } while (tolower(AddAgain) == 'y');
}

bool MarkUserForDeleteByUsername(string Username, vector<sUser>& vUsers)
{
    for (sUser& C : vUsers)
    {
        if (C.Username == Username)
        {
            C.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

bool DeleteUserByUsername(string Username, vector<sUser>& vUsers)
{
    sUser User;
    char Answer = 'n';

    if (Username == "Admin")
    {
        cout << "Admin is not deletable\n";
        return false;
    }

    if (!FindUserByUsername(Username, User, vUsers))
    {
        cout << "\nUser with Username (" << Username << ") is Not Found!";
        return false;
    }

    PrintUserCard(User);
    cout << "\n\nAre you sure you want to delete this User? [Y/N] ";
    cin >> Answer;

    if (tolower(Answer) != 'y')
        return false;

    MarkUserForDeleteByUsername(Username, vUsers);
    SaveUsersDataToFile(UsersFileName, vUsers);
    vUsers = LoadUsersDataFromFile(UsersFileName); // refresh in-memory list

    cout << "\n\nUser Deleted Successfully.";
    return true;
}

bool UpdateUserByUsername(string Username, vector<sUser>& vUsers)
{
    sUser User;
    char Answer = 'n';

    if (!FindUserByUsername(Username, User, vUsers))
    {
        cout << "\nUser with Username (" << Username << ") is Not Found!";
        return false;
    }

    PrintUserCard(User);
    cout << "\n\nAre you sure you want to update this User? [Y/N] ";
    cin >> Answer;

    if (tolower(Answer) != 'y')
        return false;

    for (sUser& C : vUsers)
    {
        if (C.Username == Username)
        {
            C = ChangeUserRecord(Username);
            break;
        }
    }

    SaveUsersDataToFile(UsersFileName, vUsers);
    cout << "\n\nUser Updated Successfully.";
    return true;
}

// ============================================================
//  Transactions (Deposit / Withdraw)
// ============================================================
// A withdrawal is simply a deposit of a negative amount,
// which keeps the balance-update logic in a single place.
bool ApplyBalanceChange(double Amount, sClient Client, vector<sClient>& vClients)
{
    if (!ConfirmTransaction())
        return false;

    for (sClient& C : vClients)
    {
        if (C.AccountNumber == Client.AccountNumber)
        {
            C.Balance += Amount;
            cout << "Done successfully. New balance: " << C.Balance << endl;
            return true;
        }
    }
    return false;
}

// ============================================================
//  Screens - Clients
// ============================================================
void ShowClientListScreen()
{
    if (!CheckAccessPermission(epShowClients))
    {
        AccessDeniedMessage();
        return;
    }

    cout << "\n-----------------------------------\n";
    cout << "\tClients List Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    PrintClientsList(vClients);
}

void ShowAddClientScreen()
{
    if (!CheckAccessPermission(epAddClients))
    {
        AccessDeniedMessage();
        return;
    }

    cout << "\n-----------------------------------\n";
    cout << "\tAdd New Client Screen";
    cout << "\n-----------------------------------\n";

    AddNewClients();
}

void ShowDeleteClientScreen()
{
    if (!CheckAccessPermission(epDeleteClients))
    {
        AccessDeniedMessage();
        return;
    }

    cout << "\n-----------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdateClientScreen()
{
    if (!CheckAccessPermission(epUpdateClients))
    {
        AccessDeniedMessage();
        return;
    }

    cout << "\n-----------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);
}

void ShowFindClientScreen()
{
    if (!CheckAccessPermission(epFindClients))
    {
        AccessDeniedMessage();
        return;
    }

    cout << "\n-----------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    sClient Client;

    if (FindClientByAccountNumber(AccountNumber, Client, vClients))
        PrintClientCard(Client);
    else
        cout << "\nClient with Account Number [" << AccountNumber << "] is not found!";
}

void ShowDepositScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDeposit Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    sClient Client;
    string AccountNumber = ReadAccountNumber();

    while (!FindClientByAccountNumber(AccountNumber, Client, vClients))
    {
        cout << "\nClient with Account Number [" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadAccountNumber();
    }

    PrintClientCard(Client);
    double Amount = ReadDepositAmount();

    ApplyBalanceChange(Amount, Client, vClients);
    SaveClientsDataToFile(ClientsFileName, vClients);
}

void ShowWithdrawScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tWithdraw Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    sClient Client;
    string AccountNumber = ReadAccountNumber();

    while (!FindClientByAccountNumber(AccountNumber, Client, vClients))
    {
        cout << "\nClient with Account Number [" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadAccountNumber();
    }

    PrintClientCard(Client);
    double Amount = ReadWithdrawAmount();

    while (Amount > Client.Balance)
    {
        cout << "Amount exceeds balance, you can withdraw up to: " << Client.Balance << endl;
        Amount = ReadWithdrawAmount();
    }

    ApplyBalanceChange(Amount * -1, Client, vClients);
    SaveClientsDataToFile(ClientsFileName, vClients);
}

void ShowTotalBalancesScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tTotal Balances Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    PrintBalancesList(vClients);
}

void ShowEndScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tProgram Ends :-)";
    cout << "\n-----------------------------------\n";
}

// ============================================================
//  Screens - Users
// ============================================================
void ShowUsersListScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tUser List Screen";
    cout << "\n-----------------------------------\n";

    vector<sUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    PrintUsersList(vUsers);
}

void ShowAddUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tAdd New User Screen";
    cout << "\n-----------------------------------\n";

    AddNewUsers();
}

void ShowDeleteUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDelete User Screen";
    cout << "\n-----------------------------------\n";

    vector<sUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadUsername();
    DeleteUserByUsername(Username, vUsers);
}

void ShowUpdateUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate User Info Screen";
    cout << "\n-----------------------------------\n";

    vector<sUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadUsername();
    UpdateUserByUsername(Username, vUsers);
}

void ShowFindUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tFind User Screen";
    cout << "\n-----------------------------------\n";

    vector<sUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadUsername();
    sUser User;

    if (FindUserByUsername(Username, User, vUsers))
        PrintUserCard(User);
    else
        cout << "\nUser with Username [" << Username << "] is not found!";
}

// ============================================================
//  Transactions Menu
// ============================================================
short ReadTransactionMenuOption()
{
    cout << "Choose what do you want to do? [1 to 4]? ";
    short Choice = 0;
    cin >> Choice;
    return Choice;
}

void GoBackToTransactionMenu()
{
    cout << "\n\nPress any key to go back to Transactions Menu...";
    system("pause>0");
    ShowTransactionMenu();
}

void PerformTransactionMenuOption(enTransactionMenuOptions Option)
{
    switch (Option)
    {
    case Deposit:
        system("cls");
        ShowDepositScreen();
        GoBackToTransactionMenu();
        break;

    case Withdraw:
        system("cls");
        ShowWithdrawScreen();
        GoBackToTransactionMenu();
        break;

    case TotalBalances:
        system("cls");
        ShowTotalBalancesScreen();
        GoBackToTransactionMenu();
        break;

    case BackToMainMenu:
        ShowMainMenu();
        break;

    default:
        cout << "\nInvalid choice, please try again.\n";
        GoBackToTransactionMenu();
        break;
    }
}

void ShowTransactionMenu()
{
    if (!CheckAccessPermission(epTransaction))
    {
        AccessDeniedMessage();
        return;
    }

    system("cls");
    cout << "===========================================\n";
    cout << "\t\tTransactions Menu Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Withdraw.\n";
    cout << "\t[3] Total Balances.\n";
    cout << "\t[4] Main Menu.\n";
    cout << "===========================================\n";

    PerformTransactionMenuOption((enTransactionMenuOptions)ReadTransactionMenuOption());
}

// ============================================================
//  Manage Users Menu
// ============================================================
int ReadManageUsersOption()
{
    cout << "Please choose option? [1 to 6]\n";
    int Choice = 0;
    cin >> Choice;
    return Choice;
}

void GoBackToManageUsersMenu()
{
    cout << "\n\nPress any key to go back to Manage Users Menu...";
    system("pause>0");
    ShowManageUsersMenu();
}

void PerformManageUserOption(enManageUserMenuOptions Option)
{
    switch (Option)
    {
    case eShowUsersList:
        system("cls");
        ShowUsersListScreen();
        GoBackToManageUsersMenu();
        break;

    case eAddNewUser:
        system("cls");
        ShowAddUserScreen();
        GoBackToManageUsersMenu();
        break;

    case eDeleteUser:
        system("cls");
        ShowDeleteUserScreen();
        GoBackToManageUsersMenu();
        break;

    case eUpdateUser:
        system("cls");
        ShowUpdateUserScreen();
        GoBackToManageUsersMenu();
        break;

    case eFindUser:
        system("cls");
        ShowFindUserScreen();
        GoBackToManageUsersMenu();
        break;

    case eMainMenu:
        system("cls");
        ShowMainMenu();
        break;

    default:
        cout << "\nInvalid choice, please try again.\n";
        GoBackToManageUsersMenu();
        break;
    }
}

void ShowManageUsersMenu()
{
    if (!CheckAccessPermission(epManageUsers))
    {
        AccessDeniedMessage();
        return;
    }

    system("cls");
    cout << "===========================================\n";
    cout << "\t\tManage Users Menu Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] List Users.\n";
    cout << "\t[2] Add New User.\n";
    cout << "\t[3] Delete User.\n";
    cout << "\t[4] Update User.\n";
    cout << "\t[5] Find User.\n";
    cout << "\t[6] Main Menu.\n";
    cout << "===========================================\n";

    PerformManageUserOption((enManageUserMenuOptions)ReadManageUsersOption());
}

// ============================================================
//  Main Menu
// ============================================================
short ReadMainMenuOption()
{
    cout << "Choose what do you want to do? [1 to 8]? ";
    short Choice = 0;
    cin >> Choice;
    return Choice;
}

void GoBackToMainMenu()
{
    cout << "\n\nPress any key to go back to Main Menu...";
    system("pause>0");
    ShowMainMenu();
}

void PerformMainMenuOption(enMainMenuOptions Option)
{
    switch (Option)
    {
    case ShowList:
        system("cls");
        ShowClientListScreen();
        GoBackToMainMenu();
        break;

    case AddClient:
        system("cls");
        ShowAddClientScreen();
        GoBackToMainMenu();
        break;

    case DeleteClient:
        system("cls");
        ShowDeleteClientScreen();
        GoBackToMainMenu();
        break;

    case UpdateClient:
        system("cls");
        ShowUpdateClientScreen();
        GoBackToMainMenu();
        break;

    case FindClient:
        system("cls");
        ShowFindClientScreen();
        GoBackToMainMenu();
        break;

    case Transactions:
        system("cls");
        ShowTransactionMenu();
        GoBackToMainMenu();
        break;

    case ManageUsers:
        system("cls");
        ShowManageUsersMenu();
        GoBackToMainMenu();
        break;

    case Logout:
        system("cls");
        Login();
        break;

    default:
        cout << "\nInvalid choice, please try again.\n";
        GoBackToMainMenu();
        break;
    }
}

void ShowMainMenu()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tMain Menu Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transactions.\n";
    cout << "\t[7] Manage Users.\n";
    cout << "\t[8] Logout.\n";
    cout << "===========================================\n";

    PerformMainMenuOption((enMainMenuOptions)ReadMainMenuOption());
}

// ============================================================
//  Login
// ============================================================
void Login()
{
    bool LoginFailed = false;
    string Username = "", Password = "";

    do
    {
        system("cls");
        cout << "============================================================\n";
        cout << "\t\tLogin\n";
        cout << "============================================================\n";

        if (LoginFailed)
        {
            cout << "Invalid username/password\n";
        }

        ReadUsernameAndPassword(Username, Password);
        LoginFailed = !LoadUserInfo(Username, Password);

    } while (LoginFailed);

    ShowMainMenu();
}

// ============================================================
//  Entry Point
// ============================================================
int main()
{
    Login();
    system("pause>0");
    return 0;
}
