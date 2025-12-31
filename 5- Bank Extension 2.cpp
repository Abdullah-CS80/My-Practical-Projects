
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;
const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";
short CurrentUserPermissions = 0;
void ShowMainMenu();
void ShowTransactionsMenu();
void ShowManageUsersMenu();
void Login();

enum enChoices { enShowClient = 1, enAddNewClients = 2, enDeleteClients = 3, enUpdataClients = 4, enFindClients = 5, enTransactionsMenu = 6, enManageUser = 7, enLogout = 8 };
enum enTransaction { enDeposit = 1, enWithdraw = 2, enShowTotalBalance = 3, enBackToMainMenu = 4 };
enum enManageUserMenu { enListUsers = 1, enAddNewUser = 2, enDeleteUser = 3, enUpdateUser = 4, enFindUser = 5, enBackToMainMenuFromManageUsers = 6 };
enum enPermission {
    enClientList = 1, enAddNewClient = 2, enDeleteClient = 4,
    enUpdateClient = 8, enFindClient = 16, enTransactions = 32, enManageUsers = 64
};
    
struct stClient {

    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

struct stUser {

    string UserName;
    string Password;
    short UserPermission;
    bool MarkForDelete = false;
};

short ReadPermissionsToSet() {
    
    char Answer = 'Y';
    short Permission = 0;
    bool IsAllTrue = true;

    cout << "\n\nDo you want to give full access? [Y/N]: ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
        return -1;

    cout << "\n\nDo you want to give access to: ";

    cout << "\n\nShow Client List: ";
    cin >> Answer;
    (Answer == 'Y' || Answer == 'y') ? Permission += enPermission::enClientList : IsAllTrue=false;

    cout << "\n\nAdd New Client: ";
    cin >> Answer;
    (Answer == 'Y' || Answer == 'y') ? Permission += enPermission::enAddNewClient : IsAllTrue = false;

    cout << "\n\nDelete Client: ";
    cin >> Answer;
    (Answer == 'Y' || Answer == 'y') ? Permission += enPermission::enDeleteClient : IsAllTrue = false;

    cout << "\n\nUpdate Client: ";
    cin >> Answer;
    (Answer == 'Y' || Answer == 'y') ? Permission += enPermission::enUpdateClient : IsAllTrue = false;

    cout << "\n\nFind Client: ";
    cin >> Answer;
    (Answer == 'Y' || Answer == 'y') ? Permission += enPermission::enFindClient : IsAllTrue = false;
    cout << "\n\nTransactions: ";
    cin >> Answer;
    (Answer == 'Y' || Answer == 'y') ? Permission += enPermission::enTransactions : IsAllTrue = false;

    cout << "\n\nManage Users: ";
    cin >> Answer;
    (Answer == 'Y' || Answer == 'y') ? Permission += enPermission::enManageUsers : IsAllTrue = false;

    if (IsAllTrue)
        Permission = -1;
    

    return Permission;
}

double ReadAmount(string Message) {

    double Amount = 0;

    cout << Message;
    cin >> Amount;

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

stUser ConvertUserLineToRecord(string LineData, string Separator = "#//#") {

    stUser Users;
    vector<string>vStrings = SpilitString(LineData, Separator);

    Users.UserName = vStrings[0];
    Users.Password = vStrings[1];
    Users.UserPermission = stoi(vStrings[2]);

    return Users;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName) {

    vector<stClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open()) {

        string Line;
        stClient Client;

        while (getline(MyFile, Line)) {

            Client = ConvertLineToRecord(Line);
            if (Client.AccountNumber == AccountNumber) {

                MyFile.close();
                return true;
            }
            vClients.push_back(Client);
        }
        MyFile.close();
    }
    return false;
}

short ReadMainMenuOptions() {

    short Choice = 0;

    cout << "\nChoose what do you want to do? [1 to 7]: ";
    cin >> Choice;

    return Choice;
}

vector <string> GetLineRecordFromFile(string FileName) {

    fstream ClientsFile;
    vector <string> vFileContent;

    ClientsFile.open(FileName, ios::in);

    if (ClientsFile.is_open()) {

        string Line;

        while (getline(ClientsFile, Line)) {
            vFileContent.push_back(Line);
        }
        ClientsFile.close();
    }
    return vFileContent;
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

void GoBackToManageUserMenu() {
   
    cout << "\n\n\nPress any key to go back to Manage User Menu... ";
    system("pause>0");
    ShowManageUsersMenu();
}

void GoBackToMainMenu() {

    cout << "\n\n\nPress any key to go back to Main Menu... ";
    system("pause>0");
    ShowMainMenu();
}

void GoBackToManageUsersMenu() {

    cout << "\n\n\nPress any key to go back to Manage Users Menu... ";
    system("pause>0");
    ShowManageUsersMenu();
}

vector <stUser> GetUsersDataFromFile(string FileName) {

    fstream UsersFile;
    vector <stUser> vUsers;

    UsersFile.open(FileName, ios::in);

    if (UsersFile.is_open()) {

        string Line;

        while (getline(UsersFile, Line)) {

            vUsers.push_back(ConvertUserLineToRecord(Line));
        }
        UsersFile.close();
    }
    return vUsers;

}

bool UserExistsByUserAndPass(stUser& User) {

    vector <stUser> vUsers = GetUsersDataFromFile(UsersFileName);

    for (stUser& U : vUsers) {

        if (U.UserName == User.UserName && U.Password == User.Password) {
            User.UserPermission = U.UserPermission;
            return true;
        }

    }
    return false;
}

bool UserExistsByUsername(string Username) {

    vector <stUser> vUsers = GetUsersDataFromFile(UsersFileName);

    for (stUser& U : vUsers) {

        if (U.UserName == Username) 
            return true;
    }
    return false;
}

stUser ReadUser() {

    stUser User;
    cout << "\nEnter Username: ";
    getline(cin >> ws, User.UserName);
    cout << "\nEnter Password: ";
    getline(cin >> ws, User.Password);

    while (!(UserExistsByUserAndPass(User))) {
        
        system("cls");

        cout << "\nInvalid Username/Password!";
        cout << "\nEnter Username: ";
        getline(cin >> ws, User.UserName);
        cout << "\nEnter Password: ";
        cin >> User.Password;
    }


    return User;
}

string ReadString(string Message) {

    string S1;

    cout << Message;
    cin >> S1;

    return S1;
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

void DeleteLineFromFile(string FileName, string Client) {

    vector<string> vFileContent = GetLineRecordFromFile(ClientsFileName);

    for (string& Line : vFileContent) {

        if (Line == Client) {
            Line = "";
        }
    }

    SaveVectorToFile(FileName, vFileContent);


}

bool FindAccountByAccountNumber(string AccountNumber, vector <stClient>& ClientData, stClient& Client) {


    for (stClient& CD : ClientData) {

        if (CD.AccountNumber == AccountNumber) {

            Client = CD;
            return true;
        }

    }
    return false;
}

stClient ReadNewClient() {

    stClient Client;
    cout << "Enter Account Number: ";

    getline(cin >> ws, Client.AccountNumber);

    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName)) {

        cout << "\n\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number\n ";
        cout << "\nEnter another Account Number: ";
        getline(cin >> ws, Client.AccountNumber);


    }

    cout << "\nEnter PinCode: ";
    getline(cin, Client.PinCode);

    cout << "\nEnter Name: ";
    getline(cin, Client.Name);

    cout << "\nEnter Phone: ";
    getline(cin, Client.Phone);

    cout << "\nEnter AccountBalance: ";
    cin >> Client.AccountBalance;

    return Client;
}

stClient UpdateClient(string AccountNumber) {

    stClient Client;

    Client.AccountNumber = AccountNumber;

    cout << "\nEnter PinCode: ";
    getline(cin >> ws, Client.PinCode);

    cout << "\nEnter your name: ";
    getline(cin, Client.Name);

    cout << "\nEnter your phone: ";
    getline(cin, Client.Phone);

    cout << "\nEnter AccountBalance: ";
    cin >> Client.AccountBalance;

    //ClientDataLine = GetRecordLine(Client);
    //ClientData.push_back(Client);

    return Client;

}

void SaveClientsDataToFile(string FileName, vector <stClient> vClients) {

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

void AddDataLineToFile(string FileName, string Line) {

    fstream MyFile;

    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open()) {

        MyFile << Line << endl;
        MyFile.close();
    }
}

void PrintShowClientScreenHeader(short NumberOfClients) {


    cout << "\n\t\t\t\t\tClient List (" << NumberOfClients << ") Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

}

vector <stClient> SeperateVectorToRecord(vector <string> vFileContent) {

    vector< stClient> ClientData;

    for (short i = 0; i < vFileContent.size(); i++) {

        ClientData.push_back(ConvertLineToRecord(vFileContent[i]));
    }
    return ClientData;
}

void PrintClintsRecordsInTable(stClient CD) {

    cout << "| " << setw(15) << left << CD.AccountNumber;
    cout << "| " << setw(10) << left << CD.PinCode;
    cout << "| " << setw(40) << left << CD.Name;
    cout << "| " << setw(12) << left << CD.Phone;
    cout << "| " << setw(12) << left << CD.AccountBalance;

}

void PrintRecord(stClient ClientData) {

    cout << "\n\nThe following are the claint details:\n";
    cout << "-------------------------------------------\n";
    cout << "Account Number : " << ClientData.AccountNumber << endl;
    cout << "Pin Code       : " << ClientData.PinCode << endl;
    cout << "Name           : " << ClientData.Name << endl;
    cout << "Phone          : " << ClientData.Phone << endl;
    cout << "Account Balance: " << ClientData.AccountBalance;
    cout << "\n-------------------------------------------\n";



}

void ShowAllClientsScreen() {

    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

    PrintShowClientScreenHeader(vClients.size());

    if (vClients.size() == 0) {

        cout << "\t\t\t\tNo Clients Available In the System!";
    }
    else {

        for (stClient CD : vClients) {
            PrintClintsRecordsInTable(CD);
            cout << endl;
        }
        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n" << endl;
    }

}

void AddNewClient() {


    stClient Client;
    Client = ReadNewClient();

    AddDataLineToFile(ClientsFileName, GetRecordLine(Client));


}

void AddNewClients() {

    char Answer = 'y';
    do {

        cout << "Adding New Client:\n\n";

        AddNewClient();

        cout << "Client Added Successfully, do you want to add more clients? [Y/N]: ";
        cin >> Answer;

    } while (toupper(Answer) == 'Y');
    
}

void ShowAddNewClientsScreen() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tAdd New Client Screen";
    cout << "\n-------------------------------------------\n";

    AddNewClients();
}

void PrintDeleteClientScreenHeader() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n-------------------------------------------\n\n";

}

void MarkClientForDeleteByAccountNumber(string AccountNumber, vector<stClient>& vClients) {

    for (stClient& C : vClients) {

        if (C.AccountNumber == AccountNumber) {
            C.MarkForDelete = true;
        }
    }
}

bool DeleteClientByAccountNumber(string AccountNumber, vector <stClient>& vClients) {

    stClient Client;
    char Answer = 'y';

    if (FindAccountByAccountNumber(AccountNumber, vClients, Client)) {

        PrintRecord(Client);

        cout << "\n\n\nAre you sure you want to delete this client? [Y/N]: ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y') {

            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);

            SaveClientsDataToFile(ClientsFileName, vClients);
            vClients = LoadClientsDataFromFile(ClientsFileName);

            cout << "\n\nClient Deleted Successfully.";
            return true;
        }

    }
    else {
        cout << "Client with Account Number (" << AccountNumber << ") is Not Found!\n";
        return false;
    }
}

void ShowDeleteClientScreen() {

    PrintDeleteClientScreenHeader();
    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadString("\nPlease enter Account Number: ");

    DeleteClientByAccountNumber(AccountNumber, vClients);
}

void PrintUpdateClientScreenHeader() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n-------------------------------------------\n\n";
}

bool UpdateClientsByAccountNumber(string AccountNumber, vector <stClient>& vClients) {

    char Answer = 'y';
    stClient Client;

    if (FindAccountByAccountNumber(AccountNumber, vClients, Client)) {

        PrintRecord(Client);

        cout << "\n\n\nAre you sure you want to update this client information? [Y/N]: ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y') {

            for (stClient& C : vClients) {

                if (C.AccountNumber == AccountNumber) {
                    C = UpdateClient(AccountNumber);
                    break;
                }
            }

            SaveClientsDataToFile(ClientsFileName, vClients);
            cout << "\n\nClient Updated Successfully.";
            return true;

        }

    }
    else {

        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }
}

void ShowUpdateClientScreen() {

    PrintUpdateClientScreenHeader();

    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
  
    string AccountNumber = ReadString("\nPlease enter Account Number: ");
    UpdateClientsByAccountNumber(AccountNumber, vClients);

}

void ShowFindClientScreen() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-------------------------------------------\n\n";

    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    stClient Client;
    string AccountNumber = ReadString("\n\nPlease enter AccountNumber: ");

    if (FindAccountByAccountNumber(AccountNumber, vClients, Client)) {

        cout << "\n\nThe following are the client details:\n";
        cout << "-------------------------------------------\n";
        PrintRecord(Client);
        cout << "\n-------------------------------------------\n";


    }
    else {
        cout << "\nClient with Account number[" << AccountNumber << "] is not found!";
    }


}

void ShowEndScreen() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tPress any key to confirm exit...";
    cout << "\n-------------------------------------------\n";
}

void GoBackToTransactionsMenu() {

    cout << "\n\n\nPress any key to go back to Transaction Menu... ";
    system("pause>0");
    ShowTransactionsMenu();

}

bool DepositToAccount(string AccountNumber, double Amount, vector<stClient>& Clients) {

    char Answer = 'Y';



    cout << "\nAre you sure you want to perform this transaction? [Y/N]: ";
    cin >> Answer;

    if (toupper(Answer) == 'Y') {

        for (stClient& C : Clients) {

            if (C.AccountNumber == AccountNumber) {

                C.AccountBalance += Amount;
                SaveClientsDataToFile(ClientsFileName, Clients);
                cout << "\n\nDone Successfully. Total Balance is: " << Amount;
                return true;

            }
        }

    }
}

void ShowDepositMenu() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\t\tDeposit Screen";
    cout << "\n-------------------------------------------";

    vector<stClient> Clients = LoadClientsDataFromFile(ClientsFileName);
    stClient Client;
    string AccountNumber = ReadString("\nPlease enter Account Number: ");

    while (!(FindAccountByAccountNumber(AccountNumber, Clients, Client))) {

        cout << "Client with [" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadString("\nPlease enter Account Number: ");

    }

    PrintRecord(Client);

    double Amount = ReadAmount("\nPlease enter deposit amount: ");

    DepositToAccount(AccountNumber, Amount, Clients);

}

bool WithdrawFromAccount(string AccountNumber, double Amount, vector<stClient>& Clients) {

    char Answer = 'Y';



    cout << "\nAre you sure you want to perform this transaction? [Y/N]: ";
    cin >> Answer;

    if (toupper(Answer) == 'Y') {

        for (stClient& C : Clients) {

            if (C.AccountNumber == AccountNumber)
            {
                C.AccountBalance -= Amount;
                SaveClientsDataToFile(ClientsFileName, Clients);
                cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;
                return true;

            }
        }

    }

}

void ShowWithdrawMenu() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\t\tWithdraw Screen";
    cout << "\n-------------------------------------------";

    vector<stClient> Clients = LoadClientsDataFromFile(ClientsFileName);
    stClient Client;
    string AccountNumber = ReadString("\nPlease enter Account Number: ");

    while (!(FindAccountByAccountNumber(AccountNumber, Clients, Client))) {

        cout << "Client with [" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadString("\nPlease enter Account Number: ");

    }

    PrintRecord(Client);

    double Amount = ReadAmount("\nPlease enter amount to withdraw: ");

    while (Amount > Client.AccountBalance) {

        cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance;
        Amount = ReadAmount("\nPlease enter amount to withdraw: ");
    }


    WithdrawFromAccount(AccountNumber, Amount, Clients);

}

void ShowTotalBalanceMenu() {

    vector<stClient> Clients = LoadClientsDataFromFile(ClientsFileName);

    cout << "\n\t\t\t\t\tClient List (" << Clients.size() << ") Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    double TotalBalances = 0;

    if (Clients.size() == 0) {
        cout << "\t\t\t\tNo Clients Available In The System!";
    }
    else {


        for (stClient Client : Clients) {
            PrintClintsRecordsInTable(Client);
            TotalBalances += Client.AccountBalance;

            cout << endl;
        }

        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n" << endl;
        cout << "\t\t\t\t\t    Total Balance = " << TotalBalances;

    }


}

void PerformTransactionsMenuOptions(enTransaction TransactionsMenuOptions) {

    switch (TransactionsMenuOptions)
    {
    case enDeposit:
        system("cls");
        ShowDepositMenu();
        GoBackToTransactionsMenu();
        break;
    case enWithdraw:
        system("cls");
        ShowWithdrawMenu();
        GoBackToTransactionsMenu();
        break;
    case enShowTotalBalance:
        system("cls");
        ShowTotalBalanceMenu();
        GoBackToTransactionsMenu();
        break;
    case enBackToMainMenu:
        system("cls");
        ShowMainMenu();
        break;
    default:
        break;
    }
}

short ReadTransactionMenuOptions() {
    short Choice = 0;

    cout << "\nChoose what do you want to do? [1 to 4]: ";
    cin >> Choice;

    return Choice;
}

void ShowTransactionsMenu() {

    cout << "===========================================";
    cout << "\n\t\tTransactions Menu Screen\n";
    cout << "===========================================";
    cout << "\n\t[1] Deposit";
    cout << "\n\t[2] Withdraw.";
    cout << "\n\t[3] Show Total Balance.";
    cout << "\n\t[4] Main Menu.";
    cout << "\n===========================================";
    PerformTransactionsMenuOptions(enTransaction(ReadTransactionMenuOptions()));
}

short ReadManageUsersMenuOptions() {
    short Choice = 0;

    cout << "\nChoose what do you want to do? [1 to 6]: ";
    cin >> Choice;

    return Choice;
}

vector<stUser> LoadUsersDataFromFile(string FileName) {

    fstream UsersFile;
    vector <stUser> vUsers;

    UsersFile.open(FileName, ios::in);

    if (UsersFile.is_open()) {

        string Line;

        while (getline(UsersFile, Line)) {

            vUsers.push_back(ConvertUserLineToRecord(Line));
        }
        UsersFile.close();
    }
    return vUsers;
}

void PrintUsersRecordsInTable(stUser User) {

    cout << "| " << setw(15) << left << User.UserName;
    cout << "| " << setw(12) << left << User.Password;
    cout << "| " << setw(40) << left << User.UserPermission;

}

void ShowListUsersScreen() {
    
    vector<stUser> Users = LoadUsersDataFromFile(UsersFileName);

    cout << "\n\t\t\t\t\tUsers List (" << Users.size() << ") User(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "User Name";
    cout << "| " << left << setw(12) << "Password";
    cout << "| " << left << setw(40) << "Permissions";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;


    for (stUser User : Users) {
        PrintUsersRecordsInTable(User);

        cout << endl;
    }

    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

}

stUser ReadNewUser() {

    stUser User;
    cout << "\nEnter Username: ";
    getline(cin >> ws, User.UserName);


    while (UserExistsByUsername(User.UserName)) {

        cout << "\n\nUser with [" << User.UserName << "] already exists, Enter another Username\n ";
        getline(cin >> ws, User.UserName);

    }
    User.Password = ReadString("\nEnter Password: ");
    User.UserPermission = ReadPermissionsToSet();

    return User;
}

string GetUserRecordLine(stUser User, string Separator = "#//#") {

    string Line = "";
    
    Line += User.UserName + Separator;
    Line += User.Password + Separator;
    Line += to_string(User.UserPermission);

    return Line;
}

void AddNewUser() {

    stUser User;
    User = ReadNewUser();
    AddDataLineToFile(UsersFileName, GetUserRecordLine(User));
}

void AddNewUsers() {

    char Answer = 'y';
    do {

        cout << "Adding New User:\n\n";

        AddNewUser();

        cout << "User Added Successfully, do you want to add more Users? [Y/N]: ";
        cin >> Answer;

    } while (toupper(Answer) == 'Y');
}

void ShowAddNewUsersScreen() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tAdd New User Screen";
    cout << "\n-------------------------------------------\n";

    AddNewUsers();
}

bool FindUserByUsername(string Username, vector <stUser>& vUsers, stUser& User) {


    for (stUser& U : vUsers) {

        if (Username==U.UserName) {

            User = U;
            return true;
        }

    }
    return false;
}

void PrintUserRecord(stUser User) {

    cout << "\n\nThe following are the user details:\n";
    cout << "-------------------------------------------\n";
    cout << "Username       : " << User.UserName << endl;
    cout << "Password       : " << User.Password << endl;
    cout << "Permissions    : " << User.UserPermission << endl;
    cout << "\n-------------------------------------------\n";

}

void MarkUserForDeleteByUsername(string Username, vector<stUser>& vUsers) {

    for (stUser& U : vUsers) {

        if (U.UserName==Username) {
            U.MarkForDelete = true;
        }
    }
}

void SaveUsersDataToFile(string FileName, vector <stUser> vUsers) {

    fstream MyFile;
    MyFile.open(FileName, ios::out);

    string Line;

    if (MyFile.is_open()) {


        for (stUser U : vUsers) {
            
            if (U.MarkForDelete == false) {
                Line = GetUserRecordLine(U);
                MyFile << Line << endl;
            }
        }

        MyFile.close();
    }
}

bool DeleteUserByUsername(string Username, vector <stUser>& vUsers) {

    stUser User;
    char Answer = 'y';
    
    if (FindUserByUsername(Username, vUsers, User)) {
        
        PrintUserRecord(User);

        cout << "\n\n\nAre you sure you want to delete this user? [Y/N]: ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y') {

            MarkUserForDeleteByUsername(Username, vUsers);
            
            SaveUsersDataToFile(UsersFileName, vUsers);
            vUsers = LoadUsersDataFromFile(UsersFileName);

            cout << "\n\nClient Deleted Successfully.";
            return true;
        }

    }
    else {
        cout << "Client with Account Number (" << Username << ") is Not Found!\n";
        return false;
    }
}

void DeleteUsers() {
     
    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadString("\n\nPlease enter Username: ");

    if (Username != "Admin") {
        DeleteUserByUsername(Username, vUsers);

    }
    else {
        cout << "\n\nYou can't Delete Admin User!";
    }
}

void ShowDeleteUserScreen() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tDelete Users Screen";
    cout << "\n-------------------------------------------\n";

    DeleteUsers();
}

stUser UpdateUser(string Username) {

    stUser User;

    User.UserName = Username;

    cout << "\nEnter Password: ";
    getline(cin >> ws, User.Password);

    User.UserPermission = ReadPermissionsToSet();

    return User;

}

bool UpdateUserByUsername(string Username, vector <stUser>& vUsers) {
    
    char Answer = 'y';
    stUser User;

    if (FindUserByUsername(Username, vUsers, User)) {

        PrintUserRecord(User);

        cout << "\n\n\nAre you sure you want to update this client information? [Y/N]: ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y') {

            for (stUser& U : vUsers) {

                if (U.UserName == Username) {
                    U = UpdateUser(Username);
                    break;
                }
            }

            SaveUsersDataToFile(UsersFileName, vUsers);
            cout << "\n\nClient Updated Successfully.";
            return true;
        }
        else {
            cout << "\nClient with Username [" << Username << "] is not found!";
        }
    }
}

void ShowUpdateUserScreen() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tUpdate Users Screen";
    cout << "\n-------------------------------------------\n";
    
    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadString("\n\nPlease enter Username: ");

    UpdateUserByUsername(Username,vUsers);
}

void ShowFindUserScreen() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tFind User Screen";
    cout << "\n-------------------------------------------\n";

    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadString("\n\nPlease enter Username: ");
    stUser User;

    if (FindUserByUsername(Username, vUsers, User)) {

        PrintUserRecord(User);

    }
    else {

        cout << "\nClient with Username [" << Username << "] is not found!";
    }
}

void PerformManageUsersOption(enManageUserMenu ManageUserChoice) {

    switch (ManageUserChoice)
    {
    case enListUsers:
        system("cls");
        ShowListUsersScreen();
        GoBackToManageUserMenu();
        break;
    case enAddNewUser:
        system("cls");
        ShowAddNewUsersScreen();
        GoBackToManageUserMenu();
        break;
    case enDeleteUser:
        system("cls");
        ShowDeleteUserScreen();
        GoBackToManageUserMenu();
        break;
    case enUpdateUser:
        system("cls");
        ShowUpdateUserScreen();
        GoBackToManageUserMenu();

        break;
    case enFindUser:
        system("cls");
        ShowFindUserScreen();
        GoBackToManageUserMenu();

        break;
    case enBackToMainMenuFromManageUsers:
        ShowMainMenu();
        break;
    default:
        break;
    }

}

void ShowManageUsersMenu() {
    
    system("cls");
    cout << "===========================================";
    cout << "\n\t\tManage Users Menu Screen\n";
    cout << "===========================================";
    cout << "\n\t[1] List Users.";
    cout << "\n\t[2] Add New User.";
    cout << "\n\t[3] Delete User.";
    cout << "\n\t[4] Update User.";
    cout << "\n\t[5] Find User.";
    cout << "\n\t[6] Main Menu.";
    cout << "\n===========================================";
    PerformManageUsersOption(enManageUserMenu(ReadManageUsersMenuOptions()));
}

bool CheckUserPermission(enPermission PermissionNeeded, short UserPermissions)
{
    return ((UserPermissions & PermissionNeeded) == PermissionNeeded);
}

void PrintAccessDeniedScreen() {
    system("cls");
    cout << "\n\n-------------------------------------------\n";
    cout << "Access Denied,";
    cout << "\nYou Don't Have Permission To Do This,";
    cout << "\nPlease Contact Your Admin.";
    cout << "\n-------------------------------------------\n";
    GoBackToMainMenu();
}

void PerformMainMenuOption(enChoices MainMenuOptions) {

    enPermission Permissions;
    
    switch (MainMenuOptions)
    {
    case enShowClient:
        system("cls");
        CheckUserPermission(enPermission::enClientList, CurrentUserPermissions) ? ShowAllClientsScreen() : PrintAccessDeniedScreen();
        GoBackToMainMenu();

        break;
    case enAddNewClients:
        system("cls");
        CheckUserPermission(enPermission::enAddNewClient, CurrentUserPermissions) ? ShowAddNewClientsScreen(): PrintAccessDeniedScreen();
        GoBackToMainMenu();

        break;
    case enDeleteClients:
        system("cls");
        CheckUserPermission(enPermission::enDeleteClient, CurrentUserPermissions) ? ShowDeleteClientScreen() : PrintAccessDeniedScreen();
        GoBackToMainMenu();

        break;
    case enUpdataClients:
        system("cls");
        CheckUserPermission(enPermission::enUpdateClient, CurrentUserPermissions) ? ShowUpdateClientScreen() : PrintAccessDeniedScreen();
        GoBackToMainMenu();

        break;
    case enFindClients:
        system("cls");
        CheckUserPermission(enPermission::enFindClient, CurrentUserPermissions) ? ShowFindClientScreen() : PrintAccessDeniedScreen();
        GoBackToMainMenu();

        break;
    case enTransactionsMenu:
        system("cls");
        CheckUserPermission(enPermission::enTransactions, CurrentUserPermissions) ? ShowTransactionsMenu() : PrintAccessDeniedScreen();
        break;
    case enManageUser:
        system("cls");
        CheckUserPermission(enPermission::enManageUsers, CurrentUserPermissions) ? ShowManageUsersMenu() : PrintAccessDeniedScreen();
        
        break;
    case enLogout:
        system("cls");
        Login();
    default:
        ShowEndScreen();
        break;
    }
}

void ShowMainMenu() {

    system("cls");
    cout << "===========================================";
    cout << "\n\t\tMain Menu Screen\n";
    cout << "===========================================";
    cout << "\n\t[1] Show Client List";
    cout << "\n\t[2] Add New Client.";
    cout << "\n\t[3] Delete Client.";
    cout << "\n\t[4] Update Client Info.";
    cout << "\n\t[5] Find Client.";
    cout << "\n\t[6] Transactions.";
    cout << "\n\t[7] Manage Users.";
    cout << "\n\t[8] Logout.";
    cout << "\n===========================================";
    PerformMainMenuOption(enChoices(ReadMainMenuOptions()));
}

void Login() {


    cout << "\n\n-------------------------------------------\n";
    cout << "\t\tLogin Screen";
    cout << "\n-------------------------------------------\n";

    stUser User = ReadUser();
    CurrentUserPermissions = User.UserPermission;
    ShowMainMenu();
}

int main()
{

    Login();
    system("pause>0");
    return 0;
}