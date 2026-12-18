
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

class Game
{
private:
    int secretNumber;
    int attempts;

public:
    Game()
    {
        secretNumber = rand() % 500 + 1;
        attempts = 0;
    }

    void Play()
    {
        int number;

        cout << "\n=== GAME: GUESS THE NUMBER ===\n";
        cout << "I guessed a number from 1 to 500.\n";

        do
        {
            cout << "Enter your number: ";
            cin >> number;

            attempts++;

            if (number < secretNumber)
            {
                cout << "The secret number is greater!\n";
            }
            else if (number > secretNumber)
            {
                cout << "The secret number is smaller!\n";
            }
            else
            {
                cout << "Congratulations! You guessed the number!\n";
                cout << "Number of attempts: " << attempts << endl;
            }

        } while (number != secretNumber);

        SaveResult();
    }

    void SaveResult()
    {
        ofstream file("statistics.txt", ios::app);

        if (file.is_open())
        {
            file << "Attempts: " << attempts << endl;
            file << "----------------------" << endl;

            file.close();

            cout << "Game result saved!\n";
        }
        else
        {
            cout << "Error opening file!\n";
        }
    }
};

class Statistics
{
public:
    void Show()
    {
        ifstream file("statistics.txt");

        if (file.is_open())
        {
            string line;

            cout << "\n=== GAME STATISTICS ===\n";

            while (getline(file, line))
            {
                cout << line << endl;
            }

            file.close();
        }
        else
        {
            cout << "No statistics available.\n";
        }
    }
};

int main()
{
    srand(time(0));

    Game game;
    Statistics statistics;

    int choice;

    do
    {
        cout << "\n===== MENU =====\n";
        cout << "1. Start game\n";
        cout << "2. Show statistics\n";
        cout << "0. Exit\n";
        cout << "Your choice: ";

        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            Game newGame;
            newGame.Play();
            break;
        }

        case 2:
            statistics.Show();
            break;

        case 0:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
