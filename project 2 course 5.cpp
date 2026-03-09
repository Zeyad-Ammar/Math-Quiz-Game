// project 2 course 5.cpp : This file contains the 'main' function. Program execution begins and ends there.
//


#include <iostream>
#include<cstdlib>
using namespace std;
enum enLevel
{
    Easy=1,Med=2,Hard=3,Mix=4
};
enum enOperationType
{
    Add = 1, Sub = 2, Mul = 3, Div = 4, Mixure = 5
};
struct stGameFeatures
{
    short GameQuestionsNumber = 0;
    enLevel GameLevel = Easy;
    enOperationType GameOperation = Add;

};
struct stQuestion
{
    short QusetionNuber = 0;
    enLevel QuestionLevel = Easy;
    enOperationType QuestionOperation = Add;
    short Number1 = 0;
    short Number2 = 0;
};

short ReadQuestionsNumber() {
    short Num;
    do
    {
        cout << "How Many Questions do you want to answer ?  ";
        
        cin >> Num;
    } while (Num<1);
  
    return Num;
}
enLevel ReadQuestionLevel() {
    short Level;
    do
    {
        cout << "Enter Questions Level [1] Easy, [2] Med, [3] Hard, [4] Mix ? ";

        cin >> Level;
    } while (Level>4||Level<1);
    
    return enLevel(Level);
}
enOperationType ReadOperationType() {
    short Operation;
    do
    {
        cout << "Enter Operation Type [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix ? ";
        
        cin >> Operation;
    } while (Operation >5||Operation<1);
    
    return enOperationType(Operation);
}
stGameFeatures FillGameFeatures() {
    stGameFeatures MyGameFeature;
    MyGameFeature.GameQuestionsNumber = ReadQuestionsNumber();
    MyGameFeature.GameLevel = ReadQuestionLevel();
    MyGameFeature.GameOperation = ReadOperationType();

    return MyGameFeature;
}
int RandomNumber(int From, int To) {
    return rand() % (To - From) + From;
}
enLevel GetQuestionLevel(enLevel MyGameLevel) {
   enLevel MyQuestion;
    switch (MyGameLevel)
    {
    case Easy:
        MyQuestion = Easy;
        break;
    case Med:
        MyQuestion= Med;
        break;
    case Hard:
        MyQuestion = Hard;
        break;
    case Mix:
        MyQuestion = enLevel(RandomNumber(1,3));
        break;
   
    }
    return MyQuestion;
}
enOperationType GetQuestionOperationType(enOperationType MyGameOperation) {
    enOperationType MyQuestion;
    switch (MyGameOperation)
    {
    case Add:
        MyQuestion = Add;
        break;
    case Sub:
        MyQuestion = Sub;
        break;
    case Mul:
        MyQuestion = Mul;
        break;
    case Div:
        MyQuestion = Div;
        break;
    case Mixure:
        MyQuestion = enOperationType(RandomNumber(1, 4));
        break;
    }
    return MyQuestion;
}
short GetQuestionNumbers(enLevel QuestionLevel) {
  
    short Number = 0;
    switch (QuestionLevel)
    {
    case Easy:
       Number = RandomNumber(1, 10);
     
        break;
    case Med:
       Number = RandomNumber(11, 50);
       
        break;
    case Hard:
      Number = RandomNumber(51, 100);

        break;
    }

    return Number;
}
stQuestion FillQuestionFeatures(stGameFeatures MyGame,short QuestionNumber) {
    stQuestion MyQuestion;
    MyQuestion.QuestionLevel = GetQuestionLevel(MyGame.GameLevel);
    MyQuestion.QuestionOperation = GetQuestionOperationType(MyGame.GameOperation);
    MyQuestion.Number1 = GetQuestionNumbers(MyQuestion.QuestionLevel);
    MyQuestion.Number2 = GetQuestionNumbers(MyQuestion.QuestionLevel);
    MyQuestion.QusetionNuber = QuestionNumber;

    return MyQuestion;
}
short Calculator(short Num1, short Num2, enOperationType QuestionOperation) {
    switch (QuestionOperation)
    {
    case Add:
        return Num1 + Num2;
        break;
    case Sub:
        return Num1 - Num2;
        break;
    case Mul:
        return Num1 * Num2;
        break;
    case Div:
        return Num1 / Num2;
        break;
    
    }
}
string GetOperationChar(enOperationType MyOperation) {
    string arrOperations[5] = { "+","-","*","/","Mix"};
    return arrOperations[MyOperation - 1];
}
void PrintQuestion(stQuestion MyQuestion,short QuestionsNumber) {
    cout << "Question [" << MyQuestion.QusetionNuber << "/" << QuestionsNumber << "]\n\n";
    cout << MyQuestion.Number1 << endl;
    cout << MyQuestion.Number2 << " "<<GetOperationChar(MyQuestion.QuestionOperation)<<endl;
    cout << "\n___________\n";
    


}
void RoundResultEffect(bool Check)
{
    switch (Check)
    {
    case 1:
        system("color 2f");
        break;
    case 0:
        system("color 4f");
        cout << "\a";
        break;
    }
}
string GetLevelName(enLevel MyLevel) {
    string arrLevelName[4] = { "Easy","Med","Hard","Mix" };
    return arrLevelName[MyLevel - 1];
}

void PrintFinalResult(short RightPoints,short WrongPoints,short NumberOfQuestions,string OperationType,string Level) {
    cout << "____________________________\n\n";
    cout << "Final Results is ";
    if (RightPoints >= WrongPoints){
        cout << "Pass :-) \n";
    RoundResultEffect(1);
    }
    else
    {
        cout << "Fail :-( \n";
        RoundResultEffect(0);
    }

    cout << "____________________________\n\n";

    cout << "Number Of Questions : " << NumberOfQuestions << endl;
    cout << "Questions Level : " << Level << endl;
    cout << "OpType : " << OperationType << endl;
    cout << "Number Of Right Answwers : " << RightPoints << endl;
    cout << "Number Of Wrong Answers : " << WrongPoints << endl;
    cout << "____________________________\n\n";




}
void ResetScreen() {
    system("cls");
    system("color 0f");
}
void PlayGame() {
    stGameFeatures MyGame;
    
  
    char Again = 'y';
    do
    {
        ResetScreen();
        short RightPoints = 0, WrongPoints = 0;
        MyGame = FillGameFeatures();
        for (short i = 1; i <= MyGame.GameQuestionsNumber; i++) {

            stQuestion MyQuestion = FillQuestionFeatures(MyGame, i);
            PrintQuestion(MyQuestion, MyGame.GameQuestionsNumber);
            short Result = 0;
            short RightResult = Calculator(MyQuestion.Number1, MyQuestion.Number2, MyQuestion.QuestionOperation);
            cin >> Result;
            if (Result == RightResult) {
                RightPoints++;
                cout << "Rigtht Answer :-)\n\n";
                RoundResultEffect(1);
            }
            else {
                WrongPoints++;
                cout << "Wrong Answer :-(\n";
                RoundResultEffect(0);
                cout << "The Ritht Answer is: " << RightResult << endl << endl;
            }
        }
        PrintFinalResult(RightPoints, WrongPoints, MyGame.GameQuestionsNumber, GetOperationChar(MyGame.GameOperation), GetLevelName(MyGame.GameLevel));

        cout << "Do you want to play Again? Y/N ?";
        cin >> Again;
    } while (Again=='y'||Again=='Y');

   
}
int main()
{
    srand((unsigned)time(NULL));
    PlayGame();
}
