
#include <iostream>
#include <string>
#include<cstdlib>
#include <ctime>

using namespace std;

enum enQuestionLevel { Easy = 1, Mid = 2, Hard = 3, Mix = 4 };

enum enOperationType { Addition = 1, Subtract = 2, Multiplication = 3, Division = 4, Mixx = 5 };

struct stOperationCalculation {

    int NumberOfQuestion = 0;
    int FirstTerm = 0;
    int SecondTerm = 0;
    int Answer = 0;
    short CorrectAnswers = 0;
    short WrongAnswers = 0;
    enQuestionLevel QuestionLevel;
    enOperationType OperationType;
};


int RandomNumber(int From, int To) {

    int RandNum = rand() % (To - From + 1) + From;
    return RandNum;
}

string QuestionLevelName(enQuestionLevel QuestionLevel) {

    string arrQuestionLevel[4] = { "Easy","Mid","Hard","Mix" };

    return arrQuestionLevel[QuestionLevel - 1];
}

string OpTypeName(enOperationType OpType) {

    string arrOpType[5] = { "Addition" , "Subtract", "Multiplication", "Division", "Mix" };
    return arrOpType[OpType - 1];
}

int GetRandomTerm(stOperationCalculation OpCalc) {

    if (OpCalc.QuestionLevel == 4)
        OpCalc.QuestionLevel = (enQuestionLevel)RandomNumber(1,3);
    
    switch (OpCalc.QuestionLevel)
    {
    case Easy:
        return int(RandomNumber(1, 9));
    case Mid:
        return int(RandomNumber(10, 49));
    case Hard: 
        return int(RandomNumber(50, 99));
    }
    
}

int ReadHowManyQuestion() {

    int NumberOfQuestions = 0;

    cout << "Enter how many question do you want to answer: ";
    cin >> NumberOfQuestions;

    return NumberOfQuestions;
}

enOperationType ReadOperationType() {

    int OpType = 0;

    cout << "\nEnter Operation type [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix: ";
    cin >> OpType;

    return (enOperationType)OpType;
}

enQuestionLevel ReadQuestionLevel() {

    int QuestionLevel = 0;

    cout << "\nEnter question level [1] Easy, [2] Mid, [3] Hard, [4] Mix: ";
    cin >> QuestionLevel;

    return (enQuestionLevel)QuestionLevel;
    
}

int GetResult(int Number1,int Number2,enOperationType OpType) {


    switch (OpType)
    {
    case Addition:
        return Number1 + Number2;
    case Subtract:
        return Number1 - Number2;
    case Multiplication:
        return Number1 * Number2;
    case Division:
        if (Number2 != 0)
            return Number1 / Number2;
        else
            return 0;
    }
}

void CheckUserAnswer(stOperationCalculation &OpCalc) {

    int Answer = 0;

    cout << "________\n";
    cin >> Answer;

    if (Answer == OpCalc.Answer) {
        OpCalc.CorrectAnswers++;
        system("color 2F");
        cout << "\n\tCorrect answer :-)\n";
    }
    else {
        OpCalc.WrongAnswers++;
        system("color 4F");
        cout << "\n\tWrong answer :-(\n";
        cout << "The correct answer is: " << OpCalc.Answer << "\n";
    }
}

enOperationType RandomOperationType() {

    return (enOperationType)RandomNumber(1, 4);

}

stOperationCalculation SetQuestionsProperties(stOperationCalculation &OpCalc) {


        OpCalc.NumberOfQuestion = ReadHowManyQuestion();
        OpCalc.QuestionLevel = ReadQuestionLevel();
        OpCalc.OperationType = ReadOperationType();

        

        return OpCalc;
}

stOperationCalculation GetQuestion(stOperationCalculation& OpCalc, enOperationType CurrentOperationType, enQuestionLevel CurrentQuestionLevel) {



    if (CurrentOperationType == Mixx){
        OpCalc.OperationType = (enOperationType)RandomNumber(1, 4);
}
    else if (CurrentQuestionLevel == Mix) {
        OpCalc.QuestionLevel = (enQuestionLevel)RandomNumber(1, 3);
    }

    OpCalc.FirstTerm = GetRandomTerm(OpCalc);
    OpCalc.SecondTerm = GetRandomTerm(OpCalc);  

    OpCalc.Answer = GetResult(OpCalc.FirstTerm, OpCalc.SecondTerm, OpCalc.OperationType);
    
    return OpCalc;
}

char GetOperationTypeSymbole(enOperationType OpType){

    char arrOpType[4] = { '+','-','*','/' };

    return arrOpType[OpType - 1];
}

void PrintQuestionResult(stOperationCalculation &OpCalc) {

    cout << OpCalc.FirstTerm << "\n";
    cout << GetOperationTypeSymbole(OpCalc.OperationType) << "\n";
    cout << OpCalc.SecondTerm << "\n";
    CheckUserAnswer(OpCalc);
        
}

string FinalResult(stOperationCalculation OpCalc) {

    if (OpCalc.CorrectAnswers > OpCalc.WrongAnswers)
        return "Passed :-)";
    else
        return "Faild :-(";
}

void PrintFinalResult(stOperationCalculation OpCalc) {

    cout << "\n______________________________\n";
    cout << "\n Final Result is "<<FinalResult(OpCalc);
    cout << "\n______________________________\n";
    cout << "\nNumber of questions   : " << OpCalc.NumberOfQuestion;
    cout << "\nQuestion Level        : " << QuestionLevelName(OpCalc.QuestionLevel);
    cout << "\nOpType                : " << OpTypeName(OpCalc.OperationType);
    cout << "\nNumber of right answer: " << OpCalc.CorrectAnswers;
    cout << "\nNumber of wrong answer: " << OpCalc.WrongAnswers;
    cout << "\n______________________________\n";

}

void StartCalculation() {

    stOperationCalculation OpCalc;

    SetQuestionsProperties(OpCalc);
    enOperationType CurrentOperationType = OpCalc.OperationType;
    enQuestionLevel CurrentQuestionLevel = OpCalc.QuestionLevel;


    for (int Questions = 1; Questions <= OpCalc.NumberOfQuestion; Questions++) {

        cout << "\n\n\nQuestion[" << Questions << "/" << OpCalc.NumberOfQuestion << "]\n";
        
        
        
        GetQuestion(OpCalc,CurrentOperationType,CurrentQuestionLevel);
        PrintQuestionResult(OpCalc);

    }
        
     PrintFinalResult(OpCalc);

}

void StartQuiz() {

    char MoreOneTry = 'Y';

    do {

        system("color 0F");
        system("cls");
        StartCalculation();

        cout << "Do you want to take the quiz again [Y/N]: ";
        cin >> MoreOneTry;

    } while (MoreOneTry == 'Y' || MoreOneTry == 'y');

}


int main()
{
    srand((unsigned)time(NULL));



    StartQuiz();


    return 0;
}

