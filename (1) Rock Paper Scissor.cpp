#include <iostream>
#include <cmath>
#include <string>
#include <cstdlib>
using namespace std;

struct strGameInfo{short unsigned UserCounter = 0, ComputerCounter = 0, DrawCounter = 0;};
enum enmRockPaperScissor { Rock = 1, Paper = 2, Scissor = 3 };

short unsigned GetRandomNumber(short unsigned From, short unsigned To)
{
	return rand() % (To - From + 1) + From;
}
short unsigned ReadPositiveNumber(string Message)
{
	short unsigned Number;
	do
	{
		cout << Message;
		cin >> Number;
	} while (Number <= 0);
	return Number;
}
short unsigned GetYourChoice()
{
	short unsigned Number;
	do
	{
		Number = ReadPositiveNumber("Please enter a number form 1 to 3:\n[1] Rock, [2] Paper, [3] Scissor: ");

	} while (Number < 1 || Number > 3);
	return Number;
}
string GetChoiceAsString(enmRockPaperScissor Choice)
{
	switch (Choice)
	{
	case Rock:
		return "Rock";
	case Paper:
		return "Paper";
	case Scissor:
		return "Scissor";
	}
}
void GetRoundResult(enmRockPaperScissor YourChoice, enmRockPaperScissor ComputerChoice, strGameInfo& GameInfo, short i)
{ 
	if (YourChoice == ComputerChoice)
	{
		cout << "___________________________Round[" << i << "]__________________________________" << endl;
		cout << "Your Choice is: " << GetChoiceAsString(YourChoice) << endl;
		cout << "Computer Choice is: " << GetChoiceAsString(ComputerChoice) << endl;
		cout << "Round Result is: Draw" << endl;
		system("color 6F");
		cout << "____________________________________________________________________" << endl;
		GameInfo.DrawCounter++;
	}
	else if ((YourChoice == enmRockPaperScissor::Rock && ComputerChoice == enmRockPaperScissor::Scissor) ||
			 (YourChoice == enmRockPaperScissor::Paper && ComputerChoice == enmRockPaperScissor::Rock) ||
			 (YourChoice == enmRockPaperScissor::Scissor && ComputerChoice == enmRockPaperScissor::Paper))
	{
		cout << "___________________________Round[" << i << "]__________________________________" << endl;

		cout << "Your Choice is: " << GetChoiceAsString(YourChoice) << endl;
		cout << "Computer Choice is: " << GetChoiceAsString(ComputerChoice) << endl;
		cout << "Round Result is: You Win" << endl;
		system("color 2F");
		cout << "_______________________________________________________________________________" << endl;
		GameInfo.UserCounter++;
		
	}
	else
	{
		cout << "___________________________Round[" << i << "]__________________________________" << endl;
		cout << "Your Choice is: " << GetChoiceAsString(YourChoice) << endl;
		cout << "Computer Choice is: " << GetChoiceAsString(ComputerChoice) << endl;
		cout << "Round Result is: Computer Wins" << endl;
		cout << "\a";
		system("color 4F");
		cout << "_______________________________________________________________________________" << endl;
		GameInfo.ComputerCounter++;
	}
	
}
void GetFinalWinner(strGameInfo GameInfo)
{
	if (GameInfo.ComputerCounter > GameInfo.UserCounter)
		cout << "\t\t\tFinal winner\t\t: " << "Computer";
	else if (GameInfo.UserCounter > GameInfo.ComputerCounter)
		cout << "\t\t\tFinal winner\t\t: " << "You";
	else
		cout << "\t\t\tFinal winner\t\t: " << "Draw";

}
bool DoYouWantToPlayAgain()
{
	char Choice;
	cout << "\n\nDo you want to play again? Y/N:";
	cin >> Choice;
	if (Choice == 'y' || Choice == 'Y')
		return 1;
	else
		return 0;
}
void GetGameResult(strGameInfo GameInfo, short unsigned NumberOfRounds)
{
	cout << "\n\n\t\t\t____________________________________________________________\n\n";
	cout << "\t\t\t\t\t\t+++ G a m e   O v e r +++\n\n";
	cout << "\n\n\t\t\t____________________________________________________________\n\n";
	cout << "\n\n\t\t\t___________________ [Game Results]__________________________\n\n";
	cout << "\t\t\tGame Rounds\t\t: " << NumberOfRounds << endl;
	cout << "\t\t\t\tYou won\t\t" << GameInfo.UserCounr << " Time(s).\n";
	cout << "\t\t\tComputer won\t\t " << GameInfo.ComputerCounter << " Time(s).\n";
	cout << "\t\t\tResult was Draw\t\t " << GameInfo.DrawCounter << " Time(s).\n";
	GetFinalWinner(GameInfo);
	cout << "\n\n\t\t\t____________________________________________________________\n\n";
}
void StartGame()
{
	do
	{
		system("color 0F");
		system("cls");
		short unsigned NumberOfRounds = ReadPositiveNumber("How many rounds will you play? ");
		enmRockPaperScissor YourChoice, ComputerChoice;
		strGameInfo GameInfo;

		for (int i = 1; i <= NumberOfRounds; i++)
		{
			cout << "\nRound [" << i << "] begins:\n\n";
			YourChoice = static_cast<enmRockPaperScissor>(GetYourChoice()); // conversion between data types.
			ComputerChoice = static_cast<enmRockPaperScissor>(GetRandomNumber(1, 3));
			GetRoundResult(YourChoice, ComputerChoice, GameInfo, i);
		}
		GetGameResult(GameInfo, NumberOfRounds);
	} while (DoYouWantToPlayAgain());
	
}	

int main()
{
	srand((unsigned)time(NULL));

	StartGame();
	system("pause");

	return 0;
}

