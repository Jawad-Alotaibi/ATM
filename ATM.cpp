#include <iostream>
#include <fstream>
#include <cstdlib>
#include "../HeaderFiles/MyInputLibrary.h"
#include "../HeaderFiles/StringLibrary.h"

using namespace std;
using namespace StringLibrary;

const string clientsFileName = "clients.txt";
// stClient currentClient;

void ShowMainMenue();
void LoginScreen();
void ShowQuickWithDrawScreen();
void ShowNormalWithDrawScreen();
void ShowDepositScreen();
void getBackToMenuScreen();

struct stClient
{
    string accountNumber;
    string pinCode;
    string name;
    string phone;
    double accountBalance;
    bool markForDelete = false;
};

stClient currentClient;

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

bool FindClientByAccountNumber(string accountNumber, vector<stClient> vClients)
{
    for (stClient &client : vClients)
    {
        if (client.accountNumber == accountNumber)
        {
            currentClient = client;
            return true;
        }
    }
    return false;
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
void DrawQuickWithDrawMenu()
{
    cout << "\t[1] 20\t\t[2] 50\n";
    cout << "\t[3] 100\t\t[4] 200\n";
    cout << "\t[5] 400\t\t[6] 600\n";
    cout << "\t[7] 800\t\t[8] 1000\n";
    cout << "\t[9] Exit\n";
}

void QuickWithdraw(enQuickWithdraw option)
{
    vector<stClient> vClients = LoadClientsFromFile(clientsFileName);
    switch (option)
    {
    case enQuickWithdraw::Twenty:
        if (currentClient.accountBalance < 20)
        {
            cout << "The amount exceeds your balance, make another choice\n";
            cout << "\nPress any key to continue...";
            cin.ignore();
            cin.get();
            ShowQuickWithDrawScreen();
            return;
        }
        currentClient.accountBalance -= 20;
        break;
    case enQuickWithdraw::Fifty:
        if (currentClient.accountBalance < 50)
        {
            cout << "The amount exceeds your balance, make another choice\n";
            cout << "\nPress any key to continue...";
            cin.ignore();
            cin.get();
            ShowQuickWithDrawScreen();
            return;
        }
        currentClient.accountBalance -= 50;
        break;
    case enQuickWithdraw::Hundred:
        if (currentClient.accountBalance < 100)
        {
            cout << "The amount exceeds your balance, make another choice\n";
            cout << "\nPress any key to continue...";
            cin.ignore();
            cin.get();
            ShowQuickWithDrawScreen();
            return;
        }
        currentClient.accountBalance -= 100;
        break;

    case enQuickWithdraw::TwoHundred:
        if (currentClient.accountBalance < 200)
        {
            cout << "The amount exceeds your balance, make another choice\n";
            cout << "\nPress any key to continue...";
            cin.ignore();
            cin.get();
            ShowQuickWithDrawScreen();
            return;
        }
        currentClient.accountBalance -= 200;
        break;

    case enQuickWithdraw::FourHundred:
        if (currentClient.accountBalance < 400)
        {
            cout << "The amount exceeds your balance, make another choice\n";
            cout << "\nPress any key to continue...";
            cin.ignore();
            cin.get();
            ShowQuickWithDrawScreen();
            return;
        }
        currentClient.accountBalance -= 400;
        break;

    case enQuickWithdraw::SixHundred:
        if (currentClient.accountBalance < 600)
        {
            cout << "The amount exceeds your balance, make another choice\n";
            cout << "\nPress any key to continue...";
            cin.ignore();
            cin.get();
            ShowQuickWithDrawScreen();
            return;
        }
        currentClient.accountBalance -= 600;
        break;

    case enQuickWithdraw::EightHundred:
        if (currentClient.accountBalance < 800)
        {
            cout << "The amount exceeds your balance, make another choice\n";
            cout << "\nPress any key to continue...";
            cin.ignore();
            cin.get();
            ShowQuickWithDrawScreen();
            return;
        }
        currentClient.accountBalance -= 800;
        break;
    case enQuickWithdraw::Thousand:
        if (currentClient.accountBalance < 1000)
        {
            cout << "The amount exceeds your balance, make another choice\n";
            cout << "\nPress any key to continue...";
            cin.ignore();
            cin.get();
            ShowQuickWithDrawScreen();
            return;
        }
        currentClient.accountBalance -= 1000;
        break;

    default:
        cout << "Invalid Option\n";
        break;
    }

    for (stClient &client : vClients)
    {
        if (client.accountNumber == currentClient.accountNumber)
        {
            client = currentClient;
        }
    }

    SaveClientsToFile(vClients, clientsFileName);
}

void CheckClientBalance()
{
    cout << "\nYour Balance is " << currentClient.accountBalance << endl;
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
// check on the condition of negative numbers and withdraw larger than the balance
void NormalWithdraw(int amount)
{

    if (amount > currentClient.accountBalance)
    {
        cout << "The amount exceeds your balance, make another choice.\n";
        cout << "\nPress any key to continue...";
        cin.ignore();
        cin.get();
        ShowNormalWithDrawScreen();
        return;
    }

    while (amount % 5 != 0)
    {
        cout << "Enter an amount multiple of 5's please? ";
        cin >> amount;
    }

    char wannaPerformWithdraw = 'n';
    cout << "Are you sure you want to perform this transaction? y/n ? ";
    cin >> wannaPerformWithdraw;

    if (toupper(wannaPerformWithdraw) == 'Y')
    {
        currentClient.accountBalance -= amount;
        SaveClientToFile(currentClient);
        cout << "Done Successfully. New Balance is: " << currentClient.accountBalance << endl;
    }
    else
        cout << "Cannot Withdraw,Contact the Bank to track your issue.";
}

void DepositMoney(int amount)
{
    while (amount < 0)
    {
        cout << "Please enter a positive amount to deposit? ";
        cin >> amount;
    }

    char wannaPerform = 'n';
    cout << "Are you sure you want to perform this transaction? y/n? ";
    cin >> wannaPerform;

    if (toupper(wannaPerform) == 'Y')
    {
        currentClient.accountBalance += amount;
        SaveClientToFile(currentClient);
        cout << "Done Successfully. New Balance is: " << currentClient.accountBalance << endl;
    }
    else
        cout << "Transaction dosen't performed successfully\n";
}

// Screens Here ----------

void ShowQuickWithDrawScreen()
{
    clearConsole();
    cout << "---------------------------------------------\n";
    cout << "\tQuick Withdraw Screen\n";
    cout << "---------------------------------------------\n";
    DrawQuickWithDrawMenu();
    cout << "---------------------------------------------\n";
    char wannaPerform = 'n';

    cout << "Your Balance is " << currentClient.accountBalance << endl;

    enQuickWithdraw option = (enQuickWithdraw)MyInputLibrary::readInRange(1, 8, "Choose what to withdraw from [1] to [8]? ");

    if (option == enQuickWithdraw::Exit)
    {
        getBackToMenuScreen();
        return;
    }

    cout << "Are You Sure you wanna perform this transaction? y/n ? ";
    cin >> wannaPerform;

    if (toupper(wannaPerform) == 'Y')
    {
        QuickWithdraw(option);
        cout << "Done Successfully. New Balance is: " << currentClient.accountBalance << endl;
    }
}

void ShowNormalWithDrawScreen()
{
    clearConsole();
    cout << "---------------------------------------------\n";
    cout << "\tNormal Withdraw Screen\n";
    cout << "---------------------------------------------\n";

    int amount = 0;
    cout << "Enter an amount multiple of 5's ? ";
    cin >> amount;
    NormalWithdraw(amount);
}

void ShowDepositScreen()
{
    cout << "---------------------------------------------\n";
    cout << "\tDeposit Screen\n";
    cout << "---------------------------------------------\n";

    int amount = 0;
    cout << "Enter a positive Deposit Amount? ";
    cin >> amount;
    DepositMoney(amount);
}

void ShowCheckBalanceScreen()
{
    cout << "---------------------------------------------\n";
    cout << "\tCheck Balance Screen\n";
    cout << "---------------------------------------------\n";
    CheckClientBalance();
}

// Screens Ends Here -----
void SwitchingBetweenMainMenuScreens(enMainMenuATM option)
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
        ClearConsole();
        currentClient = {};
        LoginScreen();
        break;
    default:
        cout << "Invalid Option\n";
        getBackToMenuScreen();
        break;
    }
}

void DrawMainMenuOptions()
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
    enMainMenuATM option = (enMainMenuATM)MyInputLibrary::readInRange(1, 5, "Choose what do you want to do? [1 to 5]? ");
    SwitchingBetweenMainMenuScreens(option);
}
void getBackToMenuScreen()
{
    cout << "\nPress any key to get Back to Main Menu...";
    cin.ignore();
    cin.get();
    DrawMainMenuOptions();
}

void LoginScreen()
{
    cout << "---------------------------------------------\n";
    cout << "\tLogin Screen\n";
    cout << "---------------------------------------------\n";

    string accountNumber = "";
    string pinCode = "";
    vector<stClient> vClients = LoadClientsFromFile(clientsFileName);
    bool loginFailed = false;

    do
    {
        cout << "Enter Account Number? ";
        cin >> accountNumber;

        cout << "Enter Pin? ";
        cin >> pinCode;

        loginFailed = !FindClientByAccountNumber(accountNumber, vClients);
        if (loginFailed)
        {
            cout << "Invalid Account Number/PinCode!\n";
        }
    } while (loginFailed);
    DrawMainMenuOptions();
}

int main()
{
    LoginScreen();
}