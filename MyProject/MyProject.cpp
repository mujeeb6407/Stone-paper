#include <iostream>
#include <cstdlib>
#include <string>
#include <fstream>
using namespace std;

// Struct to hold game data
struct GameData {
    string UserName;
    int UserWins = 0;
    int ComputerWins = 0;
    int UserChoices[100];
    int round = 0;
};

// Function to determine winner
int GetWinner(int user, int computer) {
    if (user == computer)
        return 0;
    else if ((user == 1 && computer == 3) || (user == 2 && computer == 1) || (user == 3 && computer == 2))
        return 1;
    else
        return 2;
}

// Function to get user input
void getUserInput(int* choice, string userName) {
    cout << userName << ", enter your choice: ";
    cin >> *choice;
}

// Function to show output for each round
void showRoundResult(int userChoice, int computerChoice, int result, string userName) {
    cout << userName << " chose: ";
    switch (userChoice) {
    case 1: cout << "Stone" << endl;
        break;
    case 2: cout << "Paper" << endl;
        break;
    case 3: cout << "Scissors" << endl;
        break;
    }

    cout << "Computer chose: ";
    switch (computerChoice) {
    case 1: cout << "Stone" << endl;
        break;
    case 2: cout << "Paper" << endl;
        break;
    case 3: cout << "Scissors" << endl;
        break;
    }

    switch (result) {
    case 0: cout << "It's a draw!" << endl;
        break;
    case 1: cout << userName << " wins!" << endl;
        break;
    case 2: cout << "Computer wins!" << endl;
        break;
    }
}

// Final game result function
void showFinalResult(string UserName, int UserWins, int ComputerWins) {
    cout << "\nGame Over!" << endl;
    cout << UserName << " won " << UserWins << " times." << endl;
    cout << "Computer won " << ComputerWins << " times." << endl;
    cout << "Thanks for playing the game :)" << endl;
}

int main() {
    int UserChoice;
    int* ptrUserChoice = &UserChoice;
    int ComputerChoice;

    GameData game;

    cout << "Enter your name: ";
    getline(cin, game.UserName);

    while (true) {
        cout << "\nStone (1), Paper (2), Scissors (3), Exit (0)" << endl;
        getUserInput(ptrUserChoice, game.UserName);

        if (*ptrUserChoice == 0) {
            break;
        }

        if (*ptrUserChoice < 1 || *ptrUserChoice > 3) {
            cout << "Invalid input! Try again.\n";
            continue;
        }

        game.UserChoices[game.round] = *ptrUserChoice;
        game.round++;

        ComputerChoice = (rand() % 3) + 1;

        int result = GetWinner(*ptrUserChoice, ComputerChoice);

        if (result == 1) game.UserWins++;
        else if (result == 2) game.ComputerWins++;

        showRoundResult(*ptrUserChoice, ComputerChoice, result, game.UserName);
    }

    // Show all user choices
    if (game.round > 0) {
        cout << "\nYour choices during the game were: ";
        for (int i = 0; i < game.round; i++) {
            switch (game.UserChoices[i]) {
            case 1: cout << "Stone ";
                break;
            case 2: cout << "Paper ";
                break;
            case 3: cout << "Scissors ";
                break;
            }
        }
        cout << endl;
    }
    else {
        cout << "\nYou did not make any valid moves during the game." << endl;
    }
    //function call for final result
    showFinalResult(game.UserName, game.UserWins, game.ComputerWins);

    //Saving the result by using file handlig
    ofstream outFile("GameResult.txt");
    if (outFile.is_open()) {
        outFile << "Player Name: " << game.UserName << "\n";
        outFile << "User Wins: " << game.UserWins << "\n";
        outFile << "Computer Wins: " << game.ComputerWins << "\n";
        outFile << "Choices Made: ";
        for (int i = 0; i < game.round; i++) {
            switch (game.UserChoices[i]) {
            case 1: outFile << "Stone "; break;
            case 2: outFile << "Paper "; break;
            case 3: outFile << "Scissors "; break;
            }
        }
        outFile << "\nThank you for playing!\n";
        outFile.close();
        cout << " Game result saved to GameResult.txt" << endl;
    }
    else {
        cout << " Error: Could not save game result to file." << endl;
    }

    return 0;
}


