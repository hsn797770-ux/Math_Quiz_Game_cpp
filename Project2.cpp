// Math Game
#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;
enum enLevelOfQuestion{ easy = 1, Med = 2, Hard = 3, Mix = 4};

enum enPassOrFail{Pass = 1,Fail = 2};

enum enOperationType{Add = 1, Sub = 2, Mul = 3, Div = 4,Mix1 = 5};

struct stAllInfo {
	short NumberOfQuestion = 0;
	short NumberOfRigthAnswer = 0;
	short NumberOfWrongAnswer = 0;
	enLevelOfQuestion QuestionLevel;
	enOperationType OpType;
	enPassOrFail PF;

};

int ReadHowManyquestion() {
	int NumberOfQuestion;
	cout << "Enter Number Of Question ?.. " << endl;
	cin >> NumberOfQuestion;
	return NumberOfQuestion;
}

int RandomNumber(int From, int To) {
	return rand() % (To - From + 1) + From;
}

void PrintHeadOfResults(string str)
{
	cout << "______________________________" << endl;
	cout << "Final Result is " << str << endl;
	cout << "______________________________" << endl;
}

string PassorFail(stAllInfo Info)
{
	if (Info.PF == enPassOrFail::Pass)
		return "Pass :-)";
	else
		return "Fail :-(";
}

enLevelOfQuestion LevelQuestion()
{
	short Level;
	do {
		cout << "What the level you prefer ? [1]easy ,[2]Medium, [3]Hard, [4]Mix ..." << endl;
		cin >> Level;
	} while (Level < 1 || Level > 4);
	return (enLevelOfQuestion)Level;
}

enOperationType WhatYouWantTypeExircise()
{
	short TypeExircise;
	do {
		cout << "Enter What You want Type Exircise ? .. [1]Add, [2]sub, [3]Mul, [4]Div, [5]Mix ..." << endl;
		cin >> TypeExircise;
	} while (TypeExircise < 1 || TypeExircise > 5);
	return (enOperationType)TypeExircise;
}

enOperationType Type(enOperationType OneType) {
	if(OneType == enOperationType::Mix1)
	     return (enOperationType)RandomNumber(1, 4);
	return OneType;
}

enLevelOfQuestion Level(enLevelOfQuestion Level1) {
	if (Level1 == enLevelOfQuestion::Mix)
		return (enLevelOfQuestion)RandomNumber(1, 3);
	return Level1;
}

stAllInfo QuestionWhatLevelAndTypeExircise(stAllInfo& Info)
{
	Info.QuestionLevel = LevelQuestion();
	Info.OpType = WhatYouWantTypeExircise();
	return Info;
}

void RandomExircise(int &Num1,int &Num2,enLevelOfQuestion Level)
{
	if (Level == enLevelOfQuestion::easy)
	{
	    Num1 = RandomNumber(1, 10);
		Num2 = RandomNumber(1, 10);
	}
	else if (Level == enLevelOfQuestion::Med)
	{
		Num1 = RandomNumber(1, 50);
		Num2 = RandomNumber(1, 50);
	}
	else if(Level == enLevelOfQuestion::Hard)
	{
		Num1 = RandomNumber(1, 100);
		Num2 = RandomNumber(1, 100);
	}
	else
	{
		int randomNum = RandomNumber(1, 3);
		if (randomNum == 1)
		{
			Num1 = RandomNumber(1, 10);
			Num2 = RandomNumber(1, 10);
		}
		else if (randomNum == 2)
		{
			Num1 = RandomNumber(1, 50);
			Num2 = RandomNumber(1, 50);
		}
		else
		{
			Num1 = RandomNumber(1, 100);
			Num2 = RandomNumber(1, 100);
		}
	}
	
}

string GetOPeration(enOperationType op)
{
	switch (op) {
	case enOperationType::Add:
		return "+";
	case enOperationType::Sub:
		return "-";
	case enOperationType::Mul:
		return "*";
	case enOperationType::Div:
		return "/";
	default:
		return "?";
	}
}

void CreatExircise(int Number1, int Number2, enOperationType op)
{
	cout << Number1 << "\n" << Number2 << "  " << GetOPeration(op) << "\n\n_______________" << endl;
}

void SolveTheExercise(int Num1,int Num2,enOperationType op)
{
	switch (op)
	{
	case Add:
		cout << Num1 + Num2 << endl;
		break;
	case Sub:
		cout << Num1 - Num2 << endl;
		break;
	case Mul:
		cout << Num1* Num2 << endl;
		break;
	case Div:
		cout << Num1 / Num2 << endl;
		break;
	}
	cout << endl;
	
}

bool ChecktheAnswer(int Num1, int Num2, enOperationType op, int UserAnswer)
{
	int Correct;
	switch (op)
	{
	case Add:
		Correct = Num1 + Num2;
		break;
	case Sub:
		Correct = Num1 - Num2;
		break;
	case Mul:
		Correct = Num1 * Num2;
		break;
	case Div:
		Correct = Num1 / Num2;
		break;
	}
	return UserAnswer == Correct;

}

int GetAnswer(int& Answer)
{
	cin >> Answer;
	return Answer;
}

void TitleExircise(int NumberOfquestion,stAllInfo& Info)
{
	for (int i = 1; i <= NumberOfquestion; i++)
	{
		int Num1, Num2, Answer;

		cout << "Question [" << i << "/" << NumberOfquestion << "] " << endl;
		
		enOperationType ThisOp = Type(Info.OpType);
		enLevelOfQuestion ThisLevel = Level(Info.QuestionLevel);
		RandomExircise(Num1, Num2, ThisLevel);
		CreatExircise(Num1, Num2, ThisOp);
		if (ChecktheAnswer(Num1, Num2, ThisOp, GetAnswer(Answer)))
		{
			cout << "Right !!" << endl;
			system("color 2F");
			Info.NumberOfRigthAnswer++;
		}
		else
		{
			cout << "Wrong ! Correct Answer is : ";
			system("color 4F");
			cout << "\a";
			SolveTheExercise(Num1, Num2, ThisOp);
			Info.NumberOfWrongAnswer++;
			cout << endl;
		}
	}
	if (Info.NumberOfRigthAnswer >= Info.NumberOfWrongAnswer)
		Info.PF = enPassOrFail::Pass;
	else
		Info.PF = enPassOrFail::Fail;
}

void PrintTheResults(stAllInfo Info)
{
	Info.NumberOfQuestion = Info.NumberOfRigthAnswer + Info.NumberOfWrongAnswer;
	PrintHeadOfResults(PassorFail(Info));
	cout << "Number Of Question : " << Info.NumberOfQuestion << endl;
	cout << "Number of Right Answer : " << Info.NumberOfRigthAnswer << endl;
	cout << "Number of Wrong Answer : " << Info.NumberOfWrongAnswer << endl;
	cout << "________________________________________________" << endl;
}

void ResetScreen()
{
	system("cls");
	system("color 0F");
}

void AreYouWantPlay()
{
	stAllInfo Info;
	char PlayAgain = 'y';
	do {
		ResetScreen();
		Info.NumberOfRigthAnswer = 0;
		Info.NumberOfWrongAnswer = 0;
		int NumberMyQuestion = ReadHowManyquestion();
		Info = QuestionWhatLevelAndTypeExircise(Info);
		TitleExircise(NumberMyQuestion, Info);
		PrintTheResults(Info);
		cout << "Are You Want Play Again ???.. [Y/N]" << endl;
		cin >> PlayAgain;
	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}

void PlayGame()
{
	AreYouWantPlay();
}

int main()
{
	
	srand((unsigned)time(NULL));
	PlayGame();
	return 0;
}