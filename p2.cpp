#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

enum enChoice
{
	rock = 1,
	paper = 2,
	scissors = 3
};

enum enWinner
{
	player = 1,
	computer = 2,
	draw = 3
};

struct stRoundResult
{
	short roundNumber;
	enChoice playerChoice;
	enChoice computerChoice;
	enWinner roundWinner;
	string winnerName = "";
};

struct stGameResult
{
	short numberOfRounds = 0;
	short playerWonTimes = 0;
	short computerWonTimes = 0;
	short drawTimes = 0;
	enWinner whoWin;
	string winnerName = "";
};

short getNumberOfRounds()
{
	short number;

	do
	{
		cout << "How Many Rounds 1 to 10 ?\n";
		cin >> number;
	} while (number > 10 || number < 1);

	return number;
}

enChoice readPlayerChoice()
{
	short playerChoice = 0;

	do
	{
		cout << "\nYour Choice: [1]:Rock, [2]:Paper, [3]:Scissors ?\n";
		cin >> playerChoice;
	} while (playerChoice < 1 || playerChoice > 3);

	return enChoice(playerChoice);
}

short randomNumber(short from, short to)
{
	short randomNumber = rand() % (to - from + 1) + from;

	return randomNumber;
}

enChoice getComputerChoice()
{
	return enChoice(randomNumber(1, 3));
}

enWinner roundWinner(stRoundResult roundResult)
{
	switch (roundResult.playerChoice)
	{
	case enChoice::rock:
		if (roundResult.computerChoice == enChoice::rock)
			return enWinner::draw;
		else if (roundResult.computerChoice == enChoice::paper)
			return enWinner::computer;
		else if (roundResult.computerChoice == enChoice::scissors)
			return enWinner::player;
	case enChoice::paper:
		if (roundResult.computerChoice == enChoice::paper)
			return enWinner::draw;
		else if (roundResult.computerChoice == enChoice::scissors)
			return enWinner::computer;
		else if (roundResult.computerChoice == enChoice::rock)
			return enWinner::player;
	case enChoice::scissors:
		if (roundResult.computerChoice == enChoice::scissors)
			return enWinner::draw;
		else if (roundResult.computerChoice == enChoice::rock)
			return enWinner::computer;
		else if (roundResult.computerChoice == enChoice::paper)
			return enWinner::player;
	}
}

string showWinner(enWinner winner)
{
	string winnerName[]{ "Player1", "Computer", "No Winner" };

	return winnerName[winner - 1];
}

void updateScore(stRoundResult roundResult, short& playerWonTimes, short& computerWonTimes, short& drawTimes)
{
	if (roundResult.roundWinner == enWinner::computer)
		++computerWonTimes;
	else if (roundResult.roundWinner == enWinner::player)
		++playerWonTimes;
	else if (roundResult.roundWinner == enWinner::draw)
		++drawTimes;
}

void showColor(enWinner winner)
{
	if (winner == enWinner::computer)
	{
		cout << "\a";
		system("color 4F");
	}
	else if (winner == enWinner::player)
		system("color 2F");
	else if (winner == enWinner::draw)
		system("color 6F");
}

enWinner finalWinner(stGameResult gameresult)
{
	if (gameresult.playerWonTimes == gameresult.computerWonTimes)
		return enWinner::draw;
	else if (gameresult.playerWonTimes > gameresult.computerWonTimes)
		return enWinner::player;
	else if (gameresult.playerWonTimes < gameresult.computerWonTimes)
		return enWinner::computer;
}

stGameResult fillGameResult(short numberOfRounds, short playerWonTimes, short computerWonTimes, short drawTimes)
{
	stGameResult gameResult;

	gameResult.numberOfRounds = numberOfRounds;
	gameResult.playerWonTimes = playerWonTimes;
	gameResult.computerWonTimes = computerWonTimes;
	gameResult.drawTimes = drawTimes;
	gameResult.whoWin = finalWinner(gameResult);
	gameResult.winnerName = showWinner(gameResult.whoWin);

	return gameResult;
}

string showChoice(enChoice choice)
{
	string choiceName[]{ "Rock", "Paper", "Scissors" };

	return choiceName[choice - 1];
}

void showRoundResult(stRoundResult roundResult)
{
	cout << "\n____________________Round [" << roundResult.roundNumber << "]____________________\n";
	cout << "\nPlayer1 Choice : " << showChoice(roundResult.playerChoice);
	cout << "\nComputer Choice: " << showChoice(roundResult.computerChoice);
	cout << "\nRound Winner   : [" << roundResult.winnerName << "]";
	cout << "\n_________________________________________________\n";

	showColor(roundResult.roundWinner);
}

stGameResult runGame(short numberOfRounds)
{
	stRoundResult roundResult;
	short playerWonTimes = 0, computerWonTimes = 0, drawTimes = 0;

	for (int i = 1; i <= numberOfRounds; i++)
	{
		cout << "\nRound [" << i << "] begins:\n";
		roundResult.roundNumber = i;
		roundResult.playerChoice = readPlayerChoice();
		roundResult.computerChoice = getComputerChoice();
		roundResult.roundWinner = roundWinner(roundResult);
		roundResult.winnerName = showWinner(roundResult.roundWinner);

		updateScore(roundResult, playerWonTimes, computerWonTimes, drawTimes);

		showRoundResult(roundResult);
	}

	return fillGameResult(numberOfRounds, playerWonTimes, computerWonTimes, drawTimes);
}

string tabs(short numberOfTabs)
{
	string tabs = "";

	for (int i = 1; i <= numberOfTabs; i++)
		tabs += "\t";

	return tabs;
}

void showGameOver()
{
	cout << "\n";
	cout << tabs(4) << "__________________________________________\n";
	cout << tabs(4) << "                ++ Game Over ++         \n";
	cout << tabs(4) << "__________________________________________\n";
}

void showFinalResult(stGameResult gameResult)
{
	cout << tabs(4) << "_________________[Game Result]____________\n";
	cout << tabs(4) << "Game Result        : " << gameResult.numberOfRounds << "\n";
	cout << tabs(4) << "Player1 Won Times  : " << gameResult.playerWonTimes << "\n";
	cout << tabs(4) << "Computer Won Times : " << gameResult.computerWonTimes << "\n";
	cout << tabs(4) << "Draw Times         : " << gameResult.drawTimes << "\n";
	cout << tabs(4) << "Final Winner       : [" << gameResult.winnerName << "]\n";
	cout << tabs(4) << "__________________________________________\n\n";

	showColor(gameResult.whoWin);
}

void resetScreen()
{
	system("cls");
	system("color 0F");
}

void startGame()
{
	char playAgain;

	do
	{
		resetScreen();
		stGameResult gameResult = runGame(getNumberOfRounds());
		showGameOver();
		showFinalResult(gameResult);
		cout << tabs(4) << "Do you want to play again ? Y/N ? ";
		cin >> playAgain;
	} while (playAgain == 'y' || playAgain == 'Y');
}

int main()
{
	srand((unsigned)time(NULL));

	startGame();
	return 0;
}