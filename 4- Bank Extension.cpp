
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;
const string ClientsFileName = "Clients.txt";

enum enChoices { ShowClient = 1, AddNewClients = 2, DeleteClients = 3, UpdataClients = 4, FindClients = 5, Transactions = 6, Exit = 7 };

enum enTransactions { Deposit = 1, Withdraw = 2, TotalBalance = 3, MainMenu = 4 };

struct stClient {

    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

void PrintNotExistMessage(string AccountNumber) {
    cout << "\n\nClient with [" << AccountNumber << "] does not exist.";

}

enTransactions ReadTransactionTask() {

    enTransactions TransAction;
    short Num = 0;

    cin >> Num;

    return enTransactions(Num);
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

char ConfirmationAnswer(string Message) {

    char Answer;
    cout << Message;
    cin >> Answer;

    return Answer;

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

bool FindAccountByAccountNumber(string AccountNumber, vector <stClient>& ClientData, string& DataLine) {


    for (stClient& CD : ClientData) {

        if (CD.AccountNumber == AccountNumber) {

            DataLine = GetRecordLine(CD);
            return true;
        }

    }
    return false;
}

stClient ReadNewClient(vector <stClient>& ClientData, string& ClientDataLine) {

    stClient Client;
    bool FirstTry = true;


    do {
        if (!FirstTry) {
            cout << "\n\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number\n ";

        }
        FirstTry = false;

        cout << "\nEnter Account Number: ";
        getline(cin >> ws, Client.AccountNumber);

    } while (FindAccountByAccountNumber(Client.AccountNumber, ClientData, ClientDataLine));





    cout << "\nEnter PinCode: ";
    getline(cin, Client.PinCode);

    cout << "\nEnter your name: ";
    getline(cin, Client.Name);

    cout << "\nEnter your phone: ";
    getline(cin, Client.Phone);

    cout << "\nEnter AccountBalance: ";
    cin >> Client.AccountBalance;

    ClientDataLine = GetRecordLine(Client);
    ClientData.push_back(Client);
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

bool AddNewClientToFile(string FileName, string Line) {

    fstream MyFile;

    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open()) {

        MyFile << Line << endl;
        MyFile.close();
    }
    return true;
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

void PrintNewClientScreenHeader() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tAdd New Client Screen";
    cout << "\n-------------------------------------------\n";
    cout << "\nAdding New Client:\n";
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

    cout << "-------------------------------------------\n";
    cout << "Account Number : " << ClientData.AccountNumber << endl;
    cout << "Pin Code       : " << ClientData.PinCode << endl;
    cout << "Name           : " << ClientData.Name << endl;
    cout << "Phone          : " << ClientData.Phone << endl;
    cout << "Account Balance: " << ClientData.AccountBalance;
    cout << "\n-------------------------------------------\n";



}

void PrintMainMenuScreen() {

    cout << "===========================================";
    cout << "\n\t\tMain Menu Screen\n";
    cout << "===========================================";
    cout << "\n\t[1] Show Client List";
    cout << "\n\t[2] Add New Client.";
    cout << "\n\t[3] Delete Client.";
    cout << "\n\t[4] Update Client Info.";
    cout << "\n\t[5] Find Client.";
    cout << "\n\t[6] Transactions.";
    cout << "\n\t[7] Exit.";
    cout << "\n===========================================";
    cout << "\nChoose what do you want to do? [1 to 7]: ";


}

void ShowClients(vector <string>& vFileContent, vector <stClient>& ClientData) {

    PrintShowClientScreenHeader(ClientData.size());

    for (stClient& CD : ClientData) {
        PrintClintsRecordsInTable(CD);
        cout << endl;
    }

    cout << "\n\n\nPress any key to go back to Main Menu... ";
    system("pause>0");



}

void PrintTransactionsMenu() {

    cout << "===========================================";
    cout << "\n\t\tTransactions Menu Screen\n";
    cout << "===========================================";
    cout << "\n\t[1] Deposit.";
    cout << "\n\t[2] withdraw.";
    cout << "\n\t[3] Total Balances.";
    cout << "\n\t[4] Main Menu.";
    cout << "\n===========================================";
    cout << "\nChoose what do you want to do? [1 to 4]: ";
}

enChoices ReadChoice() {

    short Num = 0;
    enChoices Choice;
    cin >> Num;


    return enChoices(Num);
}

bool AddNewClient(vector <string>& vFileContent, vector <stClient>& ClientData) {

    PrintNewClientScreenHeader();

    char Answer = 'y';
    stClient Client;
    string LineOfData;

    while (Answer == 'y' || Answer == 'Y') {

        Client = ReadNewClient(ClientData, LineOfData);

        vFileContent.push_back(LineOfData);
        AddNewClientToFile(ClientsFileName, LineOfData);

        Answer = ConfirmationAnswer("Client Added Successfully, do you want to add more clients? [Y/N]: ");
    }
    return true;
}

void PrintDeleteClientScreenHeader() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n-------------------------------------------\n\n";

}

bool DeleteClient(vector <string>& vFileContent, vector <stClient>& ClientData) {

    char Answer;
    string ClientDataLine;
    stClient Client;

    PrintDeleteClientScreenHeader();

    string AccountNumber = ReadString("\nPlease enter Account Number: ");


    if (FindAccountByAccountNumber(AccountNumber, ClientData, ClientDataLine)) {

        Client = ConvertLineToRecord(ClientDataLine);
        PrintRecord(Client);

        Answer = ConfirmationAnswer("\n\n\nAre you sure you want to delete this client? [Y/N]: ");

        if (Answer == 'y' || Answer == 'Y') {

            DeleteLineFromFile(ClientsFileName, ClientDataLine);
            vFileContent = GetLineRecordFromFile(ClientsFileName);
            ClientData = SeperateVectorToRecord(vFileContent);



        }


    }
    else {
        PrintNotExistMessage(AccountNumber);
    }

    cout << "\nPress any key to go back to the main menu...";
    system("pause>0");
    return true;




}

void PrintUpdateClientScreenHeader() {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n-------------------------------------------\n\n";
}

bool UpdataClient(vector <string>& vFileContent, vector <stClient>& ClientData) {

    PrintUpdateClientScreenHeader();
    string AccountNumber = ReadString("\nPlease enter Account Number: ");
    string ClientDataLine;
    char Answer = 'y';

    if (FindAccountByAccountNumber(AccountNumber, ClientData, ClientDataLine)) {

        PrintRecord(ConvertLineToRecord(ClientDataLine));

        Answer = ConfirmationAnswer("\n\n\nAre you sure you want to update this client information? [Y/N]: ");

        if (Answer == 'y' || Answer == 'Y') {

            for (stClient& C : ClientData) {

                if (C.AccountNumber == AccountNumber) {
                    C = UpdateClient(AccountNumber);
                    break;
                }
            }

            SaveClientsDataToFile(ClientsFileName, ClientData);
            cout << "\n\nClient Updated Successfully.";
            system("pause>0");
            return true;

        }

    }

}

bool FindClient(vector <string>& vFileContent, vector <stClient>& ClientData) {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-------------------------------------------\n\n";

    string AccountNumber = ReadString("\n\nPlease enter AccountNumber: ");
    string ClientDataLine;

    if (FindAccountByAccountNumber(AccountNumber, ClientData, ClientDataLine)) {

        cout << "\n\nThe following are the client details:\n";
        
        PrintRecord(ConvertLineToRecord(ClientDataLine));


    }
    else {
        PrintNotExistMessage(AccountNumber);
    }

    cout << "\n\n\nPress any key to go back to the main menu...";
    system("pause>0");
    return true;
}

bool DepositTransaction(vector <string>& vFileContent, vector <stClient>& ClientData) {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tDeposit Screen";
    cout << "\n-------------------------------------------\n\n";

    string AccountNumber = ReadString("\nPlease enter AccountNumber: ");
    string DataLine;
    double DepositAmount = 0;
    char Answer='y';

    if (FindAccountByAccountNumber(AccountNumber,ClientData,DataLine)) {

        cout << "\nThe following are the client details:\n";
        PrintRecord(ConvertLineToRecord(DataLine));

        cout << "Please enter deposit amount: ";
        cin >> DepositAmount;

        Answer = ConfirmationAnswer("\n\nAre you sure you want perform this transaction? [Y/N]: ");


        if (Answer == 'Y' || Answer == 'y') {

            for (stClient& C : ClientData) {

                if (C.AccountNumber == AccountNumber) {
                    C.AccountBalance += DepositAmount;
                    DepositAmount = C.AccountBalance;
                }
            }
            SaveClientsDataToFile(ClientsFileName, ClientData);
            cout << "\n\nAmount deposited successfuly.";
            cout << "\n New balance = " << DepositAmount;
        }


    }
    else {

        PrintNotExistMessage(AccountNumber);
        
    }
    cout << "\n\n\nPress any key to go back to Transaction Menu menu...";
    system("pause>0");
    return true;

}

bool WithdrawTransaction(vector <string>& vFileContent, vector <stClient>& ClientData) {

    cout << "\n\n-------------------------------------------\n";
    cout << "\tWithdraw Screen";
    cout << "\n-------------------------------------------\n\n";

    string AccountNumber = ReadString("\nPlease enter AccountNumber: ");
    string DataLine;
    double WithdrawAmount = 0;
    char Answer = 'y';

    if (FindAccountByAccountNumber(AccountNumber, ClientData, DataLine)) {

        cout << "\nThe following are the client details:\n";
        PrintRecord(ConvertLineToRecord(DataLine));

        cout << "Please enter how much to withdraw: ";
        cin >> WithdrawAmount;

        Answer = ConfirmationAnswer("\n\nAre you sure you want perform this transaction? [Y/N]: ");


        if (Answer == 'Y' || Answer == 'y') {

            for (stClient& C : ClientData) {

                if (C.AccountNumber == AccountNumber) {
                    C.AccountBalance -= WithdrawAmount;
                    WithdrawAmount = C.AccountBalance;
                }
            }
            SaveClientsDataToFile(ClientsFileName, ClientData);
            cout << "\n\nAmount withdrawed successfuly.";
            cout << "\n New balance = " << WithdrawAmount;
        }


    }
    else {

        PrintNotExistMessage(AccountNumber);

    }
    cout << "\n\n\nPress any key to go back to Transaction Menu...";
    system("pause>0");
    return true;



}

unsigned GetTotalBalances(vector <string>& vFileContent, vector <stClient>& ClientData) {

    unsigned TotalBalances = 0;

    for (stClient& C : ClientData) {
        TotalBalances += C.AccountBalance;

    }
    return TotalBalances;
}

bool TotalBalances(vector <string>& vFileContent, vector <stClient>& ClientData) {

    ShowClients(vFileContent,ClientData);
    cout << "\n\nTotal Balances = "<<GetTotalBalances(vFileContent,ClientData);
    
    cout << "\n\n\nPress any key to go back to Transactions Menu...";
    system("pause>0");
    return true;
    
}

void LunchBankApp() {


    vector <string> vFileContent = GetLineRecordFromFile(ClientsFileName);
    vector <stClient> ClientData = SeperateVectorToRecord(vFileContent);
    enChoices Choices;
    enTransactions Transaction;

    do {
        PrintMainMenuScreen();
        Choices = ReadChoice();

        switch (Choices)
        {
        case ShowClient:
            system("cls");
            ShowClients(vFileContent, ClientData);

            break;
        case AddNewClients:
            system("cls");
            AddNewClient(vFileContent, ClientData);

            break;
        case DeleteClients:
            system("cls");
            DeleteClient(vFileContent, ClientData);

            break;
        case UpdataClients:
            system("cls");
            UpdataClient(vFileContent, ClientData);

            break;
        case FindClients:
            system("cls");
            FindClient(vFileContent, ClientData);

            break;
        case Transactions:
            system("cls");

            do {

                PrintTransactionsMenu();
                Transaction = ReadTransactionTask();

                switch (Transaction)
                {
                case Deposit:
                    system("cls");
                    DepositTransaction(vFileContent,ClientData);
                    break;
                case Withdraw:
                    system("cls");
                    WithdrawTransaction(vFileContent, ClientData);
                    break;
                case TotalBalance:
                    system("cls");
                    TotalBalances(vFileContent,ClientData);
                    break;
                default:
                    break;
                }
                system("cls");

            } while (Transaction != MainMenu);

            break;
        default:
            break;
        }
        system("cls");






    } while (Choices != Exit);


    system("cls");

    cout << "\n\n-------------------------------------------\n";
    cout << "\tPress any key to confirm exit...";
    cout << "\n-------------------------------------------\n";





}

int main()
{


    LunchBankApp();

    system("pause>0");
    return 0;
}

