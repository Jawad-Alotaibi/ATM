#include <iostream>
#include <fstream>
#include <cstdlib>
#include "../HeaderFiles/MyInputLibrary.h"
#include "../HeaderFiles/StringLibrary.h"

using namespace std;
using namespace StringLibrary;

struct stClient
{
    string accountNumber;
    string pinCode;
    string name;
    string phone;
    double accountBalance;
    bool markForDelete = false;
};

void ShowMainMenue();
void LoginScreen();
void ShowQuickWithDrawScreen();
void ShowNormalWithDrawScreen();
void ShowDepositScreen();
void getBackToMenuScreen();
bool DepositBalanceToClientByAccountNumber(string accountNumber, double amount, vector<stClient> &vClients);

stClient currentClient;
const string clientsFileName = "clients.txt";

enum enMainMenuATM
{
    QuickWithDraw = 1,
    NormalWithDraw = 2,
    Deposit = 3,
    CheckBalance = 4,
    Logout = 5
};

enum enQuickWithdraw
{
    Twenty = 1,
    Fifty = 2,
    Hundred = 3,
    TwoHundred = 4,
    FourHundred = 5,
    SixHundred = 6,
    EightHundred = 7,
    Thousand = 8,
    Exit = 9
};
void clearConsole()
{
    system("clear");
}
string convertRecordToLine(stClient clientData, string delm = "#//#")
{
    return (string)clientData.accountNumber + delm + clientData.pinCode + delm +
           clientData.name + delm + clientData.phone + delm + to_string(clientData.accountBalance);
}

void printClientCard(stClient client)
{
    int width = 18; // Adjust this number based on your longest label

    cout << endl
         << "The following are client details" << endl
         << endl;
    cout << left << setw(width) << "Account Number:" << client.accountNumber << endl;
    cout << left << setw(width) << "Pin Code:" << client.pinCode << endl;
    cout << left << setw(width) << "Name:" << client.name << endl;
    cout << left << setw(width) << "Phone:" << client.phone << endl;
    cout << left << setw(width) << "Account Balance:" << client.accountBalance << endl;
}

stClient convertLineToRecord(string line, string delm = "#//#")
{
    stClient client; // declare a structure

    vector<string> vClientData = StringLibrary::splitString(line, delm);

    // Validate that we have all required fields
    if (vClientData.size() < 5)
    {
        // Return empty client if line is malformed
        client.accountNumber = "";
        client.pinCode = "";
        client.name = "";
        client.phone = "";
        client.accountBalance = 0;
        return client;
    }

    client.accountNumber = vClientData[0];
    client.pinCode = vClientData[1];
    client.name = vClientData[2];
    client.phone = vClientData[3];

    try
    {
        client.accountBalance = stod(vClientData[4]); // string to double conversion function in c++ called stod
    }
    catch (const invalid_argument &e)
    {
        client.accountBalance = 0;
    }

    return client;
}

vector<stClient> LoadClientsFromFile(string FileName)
{
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    vector<stClient> vClients;

    if (MyFile.is_open())
    {
        string line;
        stClient client;

        while (getline(MyFile, line))
        {
            client = convertLineToRecord(line);
            vClients.push_back(client);
        }
        MyFile.close();
    }

    return vClients;
}

bool FindClientByAccountNumberAndPinCode(string accountNumber, string pinCode, stClient &currentClient)
{
    vector<stClient> vClients = LoadClientsFromFile(clientsFileName);
    for (stClient &client : vClients)
    {
        if (client.accountNumber == accountNumber && client.pinCode == pinCode)
        {
            currentClient = client;
            return true;
        }
    }
    return false;
}

bool LoadClientInfo(string accountNumber, string pinCode)
{
    return FindClientByAccountNumberAndPinCode(accountNumber, pinCode, currentClient) ? true : false;
}

void ClearConsole()
{
    system("clear");
}

void SaveClientsToFile(vector<stClient> vClients, string filename)
{
    fstream file;
    file.open(filename, ios::out);

    if (file.is_open())
    {
        for (stClient &client : vClients)
        {
            file << convertRecordToLine(client) << endl;
        }
        file.close();
    }
}

short GetQuickWithdrawAmount(enQuickWithdraw option)
{
    switch (option)
    {

    case enQuickWithdraw::Twenty:
        return 20;
        break;
    case enQuickWithdraw::Fifty:

        return 50;
        break;
    case enQuickWithdraw::Hundred:
        return 100;
        break;

    case enQuickWithdraw::TwoHundred:
        return 200;
        break;

    case enQuickWithdraw::FourHundred:
        return 400;
        break;

    case enQuickWithdraw::SixHundred:
        return 600;
        break;

    case enQuickWithdraw::EightHundred:
        return 800;
        break;
    case enQuickWithdraw::Thousand:
        return 1000;
        break;

    default:
        return 0;
    }
}

void QuickWithdraw(enQuickWithdraw option)
{
    if (option == enQuickWithdraw::Exit)
    {
        return;
    }

    short withDrawAmount = GetQuickWithdrawAmount(option);

    if (withDrawAmount > currentClient.accountBalance)
    {
        cout << "The amount exceeds your balance, make another choice\n";
        cout << "\nPress any key to continue...";
        cin.ignore();
        cin.get();
        ShowQuickWithDrawScreen();
        return;
    }

    vector<stClient> vClients = LoadClientsFromFile(clientsFileName);
    if (DepositBalanceToClientByAccountNumber(currentClient.accountNumber, withDrawAmount * -1, vClients))
    {
        currentClient.accountBalance -= withDrawAmount;
    }
}

void SaveClientToFile(stClient client)
{
    vector<stClient> vClients = LoadClientsFromFile(clientsFileName);

    for (stClient &c : vClients)
    {
        if (c.accountNumber == client.accountNumber)
        {
            c.accountBalance = client.accountBalance;
        }
    }

    SaveClientsToFile(vClients, clientsFileName);
}

int ReadWithDrawAmount()
{

    int amount = 0;
    cout << "Enter an amount multiple of 5's ? ";
    cin >> amount;

    while (amount % 5 != 0)
    {
        cout << "Enter an amount multiple of 5's please? ";
        cin >> amount;
    }

    return amount;
}
void PerformNormalWithDraw()
{

    int withDrawAmount = ReadWithDrawAmount();

    if (withDrawAmount > currentClient.accountBalance)
    {
        cout << "The amount exceeds your balance, make another choice.\n";
        cout << "\nPress any key to continue...";
        cin.ignore();
        cin.get();
        ShowNormalWithDrawScreen();
        return;
    }

    vector<stClient> vClients = LoadClientsFromFile(clientsFileName);
    DepositBalanceToClientByAccountNumber(currentClient.accountNumber, withDrawAmount * -1, vClients);
    currentClient.accountBalance -= withDrawAmount;
}

bool DepositBalanceToClientByAccountNumber(string accountNumber, double amount, vector<stClient> &vClients)
{

    char wannaPerform = 'n';
    cout << "Are you sure you want to perform this transaction? y/n? ";
    cin >> wannaPerform;

    if (toupper(wannaPerform) != 'Y')
    {
        cout << "Sorry The Operation Failed try again\n";
        return false;
    }

    for (stClient &client : vClients)
    {
        if (client.accountNumber == accountNumber)
        {
            client.accountBalance += amount;
            SaveClientsToFile(vClients, clientsFileName);
            cout << "Done Successfully. New Balance is: " << client.accountBalance << endl;
            return true;
        }
        else
            cout << "Transaction dosen't performed successfully\n";
    }

    return false;
}

short ReadQuickWithdrawOptions() // The Diff between Function and Procedure is that Procedure dosen't return any type
{
    short choice = 0;

    while (choice < 1 || choice > 9)
    {
        cout << "Choose what to do from [1] to [9]? ";
        cin >> choice;
    }

    return choice;
}

double ReadDepositAmount()
{
    double amount = 0;
    cout << "Enter a positive Deposit Amount? ";
    cin >> amount;

    while (amount < 0)
    {
        cout << "Enter a positive Deposit Amount? ";
        cin >> amount;
    }

    return amount;
}
void PerformDeposit()
{
    double depositAmount = ReadDepositAmount();

    vector<stClient> vClients = LoadClientsFromFile(clientsFileName);
    DepositBalanceToClientByAccountNumber(currentClient.accountNumber, depositAmount, vClients);
    currentClient.accountBalance += depositAmount;
}
// Screens Here ----------

void ShowQuickWithDrawScreen()
{
    clearConsole();
    cout << "---------------------------------------------\n";
    cout << "\tQuick Withdraw Screen\n";
    cout << "---------------------------------------------\n";
    cout << "\t[1] 20\t\t[2] 50\n";
    cout << "\t[3] 100\t\t[4] 200\n";
    cout << "\t[5] 400\t\t[6] 600\n";
    cout << "\t[7] 800\t\t[8] 1000\n";
    cout << "\t[9] Exit\n";
    cout << "---------------------------------------------\n";
    cout << "Your Balance is " << currentClient.accountBalance << endl;
    QuickWithdraw((enQuickWithdraw)ReadQuickWithdrawOptions());
}

void ShowNormalWithDrawScreen()
{
    clearConsole();
    cout << "---------------------------------------------\n";
    cout << "\tNormal Withdraw Screen\n";
    cout << "---------------------------------------------\n";
    PerformNormalWithDraw();
}

void ShowDepositScreen()
{
    cout << "---------------------------------------------\n";
    cout << "\tDeposit Screen\n";
    cout << "---------------------------------------------\n";
    PerformDeposit();
}

void ShowCheckBalanceScreen()
{
    cout << "---------------------------------------------\n";
    cout << "\tCheck Balance Screen\n";
    cout << "---------------------------------------------\n";
    cout << "\nYour Balance is " << currentClient.accountBalance << endl;
}

// Screens Ends Here -----
void PerformMainMenuOptions(enMainMenuATM option)
{
    switch (option)
    {
    case enMainMenuATM::QuickWithDraw:
        ClearConsole();
        ShowQuickWithDrawScreen();
        getBackToMenuScreen();
        break;
    case enMainMenuATM::NormalWithDraw:
        ClearConsole();
        ShowNormalWithDrawScreen();
        getBackToMenuScreen();
        break;
    case enMainMenuATM::Deposit:
        ClearConsole();
        ShowDepositScreen();
        getBackToMenuScreen();
        break;
    case enMainMenuATM::CheckBalance:
        ClearConsole();
        ShowCheckBalanceScreen();
        getBackToMenuScreen();
        break;
    case enMainMenuATM::Logout:
        currentClient = {};
        LoginScreen();
        break;
    default:
        cout << "Invalid Option\n";
        getBackToMenuScreen();
        break;
    }
}

void ShowMainMenuOptions()
{
    clearConsole();
    cout << "---------------------------------------------\n";
    cout << "\tATM Main Menu Screen\n";
    cout << "---------------------------------------------\n";
    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Logout.\n";
    cout << "---------------------------------------------\n";
    PerformMainMenuOptions((enMainMenuATM)MyInputLibrary::readInRange(1, 5, "Choose what do you want to do? [1 to 5]? "));
}
void getBackToMenuScreen()
{
    cout << "\nPress any key to get Back to Main Menu...";
    cin.ignore();
    cin.get();
    ShowMainMenuOptions();
}

void LoginScreen()
{
    string accountNumber = "";
    string pinCode = "";
    bool loginFailed = false;

    do
    {
        ClearConsole();
        cout << "---------------------------------------------\n";
        cout << "\tLogin Screen\n";
        cout << "---------------------------------------------\n";

        if (loginFailed)
        {
            cout << "Invalid Account Number/PinCode!\n";
        }

        cout << "Enter Account Number? ";
        cin >> accountNumber;

        cout << "Enter Pin? ";
        cin >> pinCode;

        loginFailed = !LoadClientInfo(accountNumber, pinCode);

    } while (loginFailed);
    ShowMainMenuOptions();
}

int main()
{
    LoginScreen();
}