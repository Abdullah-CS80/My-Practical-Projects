
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;

struct stClient {

    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
};

enum enMainMenuOptions { enQuickWithdraw = 1, enNormalWithdraw = 2, enDeposit = 3, enCheckBalance = 4, enLogout = 5 };
enum enManageUserMenu { enListUsers = 1, enAddNewUser = 2, enDeleteUser = 3, enUpdateUser = 4, enFindUser = 5, enBackToMainMenuFromManageUsers = 6 };
enum enQuickWithdrawOptions { en20 = 1, en50 = 2, en100 = 3, en200 = 4, en400 = 5, en600 = 6, en800 = 7, en1000 = 8, enExit = 9 };

stClient CurrentClient;

const string ClientsFileName = "Clients.txt";
void ShowMainMenu();
void ShowQuickWithdrawScreen();
void ShowNormalWithdrawScreen();
void Login();

int ReadAmountToNormalWithdraw(string Message) {
    
    int Amount = 0;

    do {
        cout << Message;
        cin >> Amount;
    } while (Amount % 5 != 0);

    return Amount;
}

int ReadAmountToDeposit(string Message) {

    int Amount = 0;

    do {
        cout << Message;
        cin >> Amount;
    } while (Amount < 0);
   
    return Amount;
}

vector<string> SpilitString(string& Line, string Separator = "#//#") {

    vector<string> vStrings;

    string sWord = "";
    short Pos = 0;

    while ((Pos = Line.find(Separator)) != std::string::npos) {

        sWord = Line.substr(0, Pos);

        if (sWord != "") {
            vStrings.push_back(sWord);
        }

        Line.erase(0, Pos + Separator.length());
    }

    if (sWord != "") {
        vStrings.push_back(Line);
    }

    return vStrings;
}

stClient ConvertLineToRecord(string LineData, string Separator = "#//#") {

    stClient Client;
    vector<string>vStrings = SpilitString(LineData, Separator);

    Client.AccountNumber = vStrings[0];
    Client.PinCode = vStrings[1];
    Client.Name = vStrings[2];
    Client.Phone = vStrings[3];
    Client.AccountBalance = stod(vStrings[4]);

    return Client;
}

string GetRecordLine(stClient ClientData, string Separator = "#//#") {

    string LineRecord = "";

    LineRecord += ClientData.AccountNumber + Separator;
    LineRecord += ClientData.PinCode + Separator;
    LineRecord += ClientData.Name + Separator;
    LineRecord += ClientData.Phone + Separator;
    LineRecord += to_string(ClientData.AccountBalance);

    return LineRecord;

}

vector<stClient> SaveClientsDataToFile(string FileName, vector <stClient> vClients) {

    fstream MyFile;
    MyFile.open(FileName, ios::out);

    string Line;

    if (MyFile.is_open()) {


        for (stClient C : vClients) {

             
            
            Line = GetRecordLine(C);
            MyFile << Line << endl;
        }

        MyFile.close();
    }
    return vClients;
}

void SaveVectorToFile(string FileName, vector <string> vFileContent) {

    fstream ClientsFile;
    ClientsFile.open(FileName, ios::out);

    if (ClientsFile.is_open()) {

        for (string Line : vFileContent) {

            if (Line != "") {
                ClientsFile << Line << endl;

            }

        }
        ClientsFile.close();

    }

}

vector<stClient>LoadClientsDataFromFile(string FileName) {

    fstream ClientsFile;
    vector <stClient> vClients;

    ClientsFile.open(FileName, ios::in);

    if (ClientsFile.is_open()) {

        string Line;

        while (getline(ClientsFile, Line)) {

            vClients.push_back(ConvertLineToRecord(Line));
        }
        ClientsFile.close();
    }
    return vClients;

}

void GoBackToMainMenu() {

    cout << "\n\nPress any key to go back to main menu...";
    system("pause>0");
    ShowMainMenu();
}

bool FindUserByUsernameAndPassword(string Username, string Password,stClient &Client) {

    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

    for (stClient Clients : vClients) {

        if (Username == Clients.AccountNumber && Password == Clients.PinCode) {

            Client = Clients;
            
            return true;
        }

    }
    return false;
}

bool LoadUserInfo(string Username, string Password) {

    if (FindUserByUsernameAndPassword(Username, Password,CurrentClient))
        return true;
    else
        return false;

}

short ReadQuikWithdrawOptions() {

    short Choice = 0;
    cout << "\nChoose what to withdraw from [1 to 8]: ";
    cin >> Choice;

    return Choice;
}

short GetWithdrawAmount(short Choice) {

    switch (Choice)
    {
    case 1:
        return 20;
    case 2:
        return 50;
    case 3:
        return 100;
    case 4:
        return 200;
    case 5:
        return 400;
    case 6:
        return 600;
    case 7:
        return 800;
    case 8:
        return 1000;
    default:
        return 0;
    }

}

bool PerformTransaction(string AccountNumber,int BalanceToPerform,vector<stClient>vClients) {

    char Answer = 'n';

    cout << "\n\nAre you sure you want perform this transaction? [Y/N]: ";
    cin >> Answer;

    if (toupper(Answer) == 'Y') {



        for (stClient& C : vClients) {

            if (C.AccountNumber == AccountNumber) {
                C.AccountBalance += BalanceToPerform;
                SaveClientsDataToFile(ClientsFileName, vClients);
                cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;
                return true;
            }
        }
        return false;
    }

}

void PerformQuickWithdrawOption(short QuickWithdrawOption) {

    if (QuickWithdrawOption == 9)
        return;

    short WithDrawBalance = GetWithdrawAmount(QuickWithdrawOption);
    
    if (CurrentClient.AccountBalance < WithDrawBalance) {

        cout << "\n\nThe amount exceeds your balance, make another choice.";
        cout << "\nPress any key to continue.";
        system("pause>0");
        ShowQuickWithdrawScreen();
        return;
    }
    
    vector<stClient>vClients = LoadClientsDataFromFile(ClientsFileName);
    PerformTransaction(CurrentClient.AccountNumber, WithDrawBalance * -1,vClients);
    CurrentClient.AccountBalance -= WithDrawBalance;
    
}

void ShowQuickWithdrawScreen() {

        system("cls");
        cout << "===========================================\n";
        cout << "\t\tQuick Withdraw\n";
        cout << "===========================================\n";
        cout << "\t[1] 20\t\t[2] 50\n";
        cout << "\t[3] 100\t\t[4] 200\n";
        cout << "\t[5] 400\t\t[6] 600\n";
        cout << "\t[7] 800\t\t[8] 1000\n";
        cout << "\t[9] Exit\n";
        cout << "===========================================\n";
        cout << "Your Balance is " << CurrentClient.AccountBalance;

        PerformQuickWithdrawOption(ReadQuikWithdrawOptions());
                       
}

void PerformNormalWithdrawOption(short NormalWithdrawAmount) {

    if (CurrentClient.AccountBalance < NormalWithdrawAmount) {

        cout << "\n\nThe amount exceeds your balance, make another choice.";
        cout << "\nPress any key to continue.";
        system("pause>0");
        ShowNormalWithdrawScreen();
        return;
    }

    vector<stClient>vClients = LoadClientsDataFromFile(ClientsFileName);
    PerformTransaction(CurrentClient.AccountNumber, NormalWithdrawAmount * -1, vClients);
    CurrentClient.AccountBalance -= NormalWithdrawAmount;

}

void ShowNormalWithdrawScreen() {

    system("cls");
    cout << "===========================================";
    cout << "\n\t\tNormal Withdraw\n";
    cout << "===========================================";

    PerformNormalWithdrawOption(ReadAmountToNormalWithdraw("\nEnter an amount multiple of 5's: "));
}   

void PerformDepositAmount() {

    int DepositAmount = ReadAmountToDeposit("\n\nEnter a positive deposit amount: ");

    vector<stClient>vClients = LoadClientsDataFromFile(ClientsFileName);
    PerformTransaction(CurrentClient.AccountNumber, DepositAmount, vClients);
    CurrentClient.AccountBalance += DepositAmount;

}

void ShowDepositScreen() {

    system("cls");
    cout << "===========================================";
    cout << "\n\t\tDeposit Screen\n";
    cout << "===========================================";

    PerformDepositAmount();

}

void ShowCheckBalanceScreen() {

    system("cls");
    cout << "===========================================";
    cout << "\n\t\tCheck Balance Screen\n";
    cout << "===========================================";
    cout << "\nYour Balance is " << CurrentClient.AccountBalance<<"\n";

}

void PerformMainMenuOption(enMainMenuOptions MainMenuChoice) {

    switch (MainMenuChoice)
    {
    case enQuickWithdraw:
        ShowQuickWithdrawScreen();
        GoBackToMainMenu();
        break;
    case enNormalWithdraw:
       ShowNormalWithdrawScreen();
        GoBackToMainMenu();
        break;
    case enDeposit:
        ShowDepositScreen();
        GoBackToMainMenu();
        break;
    case enCheckBalance:
        ShowCheckBalanceScreen();
        GoBackToMainMenu();
        break;
    case enLogout:
        Login();
        break;

    }

}

short ReadMainMenuOptions() {

    short Choice = 0;
    cout << "\nChoose what do you want to do? [1 to 5]: ";
    cin >> Choice;

    return Choice;
}

void ShowMainMenu() {

    system("cls");
    cout << "===========================================";
    cout << "\n\t\tMain Menu Screen\n";
    cout << "===========================================";
    cout << "\n\t[1] Quick Withdraw";
    cout << "\n\t[2] Normal Withdraw.";
    cout << "\n\t[3] Deposit.";
    cout << "\n\t[4] Check Balance.";
    cout << "\n\t[5] Logout.";
    cout << "\n===========================================";
    PerformMainMenuOption(enMainMenuOptions(ReadMainMenuOptions()));
}



void Login() {

    bool LoginFailed = false;
    string Username, Password;

    do {
        system("cls");

        cout << "\n\n-------------------------------------------\n";
        cout << "\t\tLogin Screen";
        cout << "\n-------------------------------------------\n";

        if (LoginFailed) {
            cout << "\nInvalid Username/Password!\n";
        }

        cout << "\nEnter Username: ";
        cin >> Username;

        cout << "\nEnter Password: ";
        cin >> Password;

        LoginFailed = !LoadUserInfo(Username, Password);

    } while (LoginFailed);

    ShowMainMenu();
}

int main()
{
    
    Login();

    system("pause>0");
    return 0;
}

