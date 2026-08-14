/*
 * ============================================================
 *  Bank Client Management System
 * ============================================================
 *  A console-based C++ application for managing bank clients
 *  and their transactions.
 *
 *  Features:
 *    - Add, update, delete, and search clients
 *    - Persist client records to a text file
 *    - Deposit and withdraw funds
 *    - View total balances across all clients
 *
 *  Data is stored in a flat text file using a custom delimiter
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
const string FileName = "Clients.txt";

enum enMainMenuOptions
{
    ShowList = 1,
    AddClient = 2,
    DeleteClient = 3,
    UpdateClient = 4,
    FindClient = 5,
    Transactions = 6,
    Exit = 7
};

enum enTransactionMenuOptions
{
    Deposit = 1,
    Withdraw = 2,
    TotalBalances = 3,
    BackToMainMenu = 4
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

// ============================================================
//  Forward Declarations
// ============================================================
void ShowMainMenu();
void ShowTransactionMenu();
void GoBackToMainMenu();
void GoBackToTransactionMenu();
string ConvertRecordToLine(sClient Client, string Seperator = "#//#");
vector<sClient> LoadClientsDataFromFile(string FileName);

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

// ============================================================
//  File I/O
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
//  Console Input Helpers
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

    while (ClientExistsByAccountNumber(FileName, Client.AccountNumber))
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
//  Print Helpers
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
//  Client Operations (Add / Delete / Update)
// ============================================================
void AddNewClient()
{
    sClient Client = ReadNewClient();
    AppendClientToFile(FileName, ConvertRecordToLine(Client));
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
    SaveClientsDataToFile(FileName, vClients);
    vClients = LoadClientsDataFromFile(FileName); // refresh in-memory list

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

    SaveClientsDataToFile(FileName, vClients);
    cout << "\n\nClient Updated Successfully.";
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
//  Screens
// ============================================================
void ShowClientListScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tClients List Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(FileName);
    PrintClientsList(vClients);
}

void ShowAddClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tAdd New Client Screen";
    cout << "\n-----------------------------------\n";

    AddNewClients();
}

void ShowDeleteClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(FileName);
    string AccountNumber = ReadAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdateClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(FileName);
    string AccountNumber = ReadAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);
}

void ShowFindClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(FileName);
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

    vector<sClient> vClients = LoadClientsDataFromFile(FileName);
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
    SaveClientsDataToFile(FileName, vClients);
}

void ShowWithdrawScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tWithdraw Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(FileName);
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
    SaveClientsDataToFile(FileName, vClients);
}

void ShowTotalBalancesScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tTotal Balances Screen";
    cout << "\n-----------------------------------\n";

    vector<sClient> vClients = LoadClientsDataFromFile(FileName);
    PrintBalancesList(vClients);
}

void ShowEndScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tProgram Ends :-)";
    cout << "\n-----------------------------------\n";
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
//  Main Menu
// ============================================================
short ReadMainMenuOption()
{
    cout << "Choose what do you want to do? [1 to 7]? ";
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
        break;

    case Exit:
        system("cls");
        ShowEndScreen();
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
    cout << "\t[7] Exit.\n";
    cout << "===========================================\n";

    PerformMainMenuOption((enMainMenuOptions)ReadMainMenuOption());
}

// ============================================================
//  Entry Point
// ============================================================
int main()
{
    ShowMainMenu();
    system("pause>0");
    return 0;
}
