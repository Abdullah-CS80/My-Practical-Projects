
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

enum enWinner { User = 1, Computer = 2, Draw = 3 };

enum enGameChoices { Rock = 1, Paper = 2, Scissor = 3 };

struct stRoundInfo {

    short Round = 0;
    enGameChoices UserChoice;
    enGameChoices ComputerChoice;
    enWinner Winner;
    string WinnerName;

};

struct stGameResult {

    short GameRound = 0;
    short UserWinTimes = 0;
    short ComputerWinTimes = 0;
    short DrawTimes = 0;
    enWinner GameWinner;
    string WinnerName;

};

string ChoiceName(enGameChoices Choice) {

    string arrChoiceName[3] = { "Rock","Paper","Scissor" };

    return arrChoiceName[Choice - 1];
}

int RandomNumber(int From, int To) {

    int RandNum = rand() % (To - From + 1) + From;
    return RandNum;
}

int ReadNumberInRange(int From,int To, string Message) {

    int Number = 0;
    
    do {

        cout << Message;
        cin >> Number;

    } while (Number < From || Number>To);
   

    return Number;
}

enGameChoices ReadUserChoice() {

    return (enGameChoices)ReadNumberInRange(1,3,"\nEnter your Choice: [1] For Rock, [2] For Paper, [3] For Scissor: ");
}

enGameChoices GetComputerChoice() {

    return (enGameChoices)RandomNumber(1,3);
}

int ReadHowManyRound() {

    int Number = 0;

    do {
        cout << "How many round you wanna play: ";
        cin >> Number;
    } while (Number < 1);

    return Number;
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo) {

    if (RoundInfo.UserChoice == RoundInfo.ComputerChoice)
        return enWinner::Draw;

    switch (RoundInfo.UserChoice)
    {
    case enGameChoices::Rock:
        if (RoundInfo.ComputerChoice == enGameChoices::Scissor)
            return enWinner::User;
    case enGameChoices::Paper:
        if (RoundInfo.ComputerChoice == enGameChoices::Rock)
            return enWinner::User;
    case enGameChoices::Scissor:
        if (RoundInfo.ComputerChoice == enGameChoices::Paper)
            return enWinner::User;

    }
    return enWinner::Computer;
}

enWinner WhoWonTheGame(short UserWinTimes, short ComputerWinTimes, short DrawTimes) {

    if (ComputerWinTimes > UserWinTimes)
        return enWinner::Computer;
    else if (UserWinTimes > ComputerWinTimes)
        return enWinner::User;
    else
        return enWinner::Draw;
}

string WinnerName(enWinner Winner) {

    string arrWinnerName[3] = { "User","Computer","Draw" };

    return arrWinnerName[Winner - 1];
}

string Tab(short NumberOfTabs) {

    string Tabs = "";

    for (int i = 1; i <= NumberOfTabs; i++) {
        Tabs = Tabs + "\t";
    }
    return Tabs;
}

void PrintRoundResults(stRoundInfo RoundInfo) {

    cout << "\n\n_____________Round[" << RoundInfo.Round << "]_____________\n\n";
    cout << "User Choice    : " << ChoiceName(RoundInfo.UserChoice) << endl;
    cout << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
    cout << "Round Winner   : [" << RoundInfo.WinnerName << "]\n";
    cout << "\n__________________________________\n" << endl;

}

stGameResult FillGameResult(int NumberOfRound, short UserWinTimes, short ComputerWinTimes, short DrawTimes) {

    stGameResult GameResult;

    GameResult.GameRound = NumberOfRound;
    GameResult.UserWinTimes = UserWinTimes;
    GameResult.ComputerWinTimes = ComputerWinTimes;
    GameResult.DrawTimes = DrawTimes;
    GameResult.GameWinner = WhoWonTheGame(UserWinTimes,ComputerWinTimes,DrawTimes);
    GameResult.WinnerName = WinnerName(GameResult.GameWinner);

    return GameResult;
}

stGameResult PlayGame(int Round) {

    stRoundInfo RoundInfo;

    short UserWinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

    for (short GameRound = 1; GameRound <= Round; GameRound++) {

        RoundInfo.UserChoice = ReadUserChoice();
        RoundInfo.ComputerChoice = GetComputerChoice();
        RoundInfo.Round=GameRound;
        RoundInfo.Winner = WhoWonTheRound(RoundInfo);
        RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

        if (RoundInfo.Winner == enWinner::Computer)
        {
            ComputerWinTimes++;
            system("color 4F");
            cout << "\a";
        }
        else if (RoundInfo.Winner == enWinner::User) {

            UserWinTimes++;
            system("color 2F");
        }
        else {
            DrawTimes++;
            system("color 6F");
        }

        PrintRoundResults(RoundInfo);
    }
    

    return FillGameResult(Round,UserWinTimes,ComputerWinTimes,DrawTimes);
}


void ResetTheScreen() {

    system("cls");
    system("color 0F");
}

void ShowGameOverScreen() {

    cout << "\n\n";
    cout << Tab(2) << "________________________________________________" << "\n";
    cout << Tab(2) << "           +++ G A M E  O V E R +++\n";
    cout << Tab(2) << "________________________________________________" << "\n\n";

}

void ShowFinalGameResults(stGameResult GameResults) {

    cout << Tab(2) << "_________________[Game Results]_________________" << "\n";
    cout << Tab(2) << "Game Rounds       : " << GameResults.GameRound << "\n";
    cout << Tab(2) << "User win times    : " << GameResults.UserWinTimes << "\n";
    cout << Tab(2) << "Computer win times: " << GameResults.ComputerWinTimes << "\n";
    cout << Tab(2) << "Draw times        : " << GameResults.DrawTimes << "\n";
    cout << Tab(2) << "Game winner       : " << GameResults.WinnerName << endl;
    cout << Tab(2) << "________________________________________________" << "\n";

}

void StartGame() {

    char AnotherGame = 'y';

    do {

        ResetTheScreen();
        stGameResult GameResults = PlayGame(ReadHowManyRound());
        ShowGameOverScreen();
        ShowFinalGameResults(GameResults);


        cout << endl << Tab(2) << "Do you wanna play again ? [Y / N] : ";
        cin >> AnotherGame;

    } while (AnotherGame == 'y' || AnotherGame == 'Y');
}

int main()
{
    srand((unsigned)time(NULL));

    StartGame();

    return 0;
}

