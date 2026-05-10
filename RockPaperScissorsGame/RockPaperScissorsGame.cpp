#include <iostream>
#include <cstdlib>
#include <windows.h>
using namespace std;

int HowManyRounds(string Message)
{
    int Number;

    do
    {
        cout << Message;
        cin >> Number;

    } while (Number < 0);

    return Number;
}

int RandomNumber(int From, int To)
{
    int RandomNumber = rand() % (To - From + 1) + From;
    return RandomNumber;
}

enum enGameChoice { Stone = 1, Paper = 2, Secissor = 3 };

void WhoWin(enGameChoice Player, enGameChoice Computer, int& PlayerWonTimes, int& CopmuterWonTimes, int& DrawTimes)
{

    if (Player == enGameChoice::Stone)
    {
        if (Computer == enGameChoice::Paper)
        {
            cout << "Computer";
            cout << system("color 4f");
            Beep(750, 300);
            CopmuterWonTimes++;
        }
        else if (Computer == enGameChoice::Secissor)
        {
            cout << "Player 1";
            cout << system("color 2f");
            PlayerWonTimes++;
        }
        else if (Computer == enGameChoice::Stone)
        {
            cout << "No Winner";
            cout << system("color 6f");
            DrawTimes++;
        }
    }

    else if (Player == enGameChoice::Paper)
    {
        if (Computer == enGameChoice::Paper)
        {
            cout << "No Winner";
            cout << system("color 6f");
            DrawTimes++;
        }
        else if (Computer == enGameChoice::Secissor)
        {
            cout << "Computer";
            cout << system("color 4f");
            Beep(750, 300);
            CopmuterWonTimes++;
        }
        else if (Computer == enGameChoice::Stone)
        {
            cout << "Player";
            cout << system("color 2f");
            PlayerWonTimes++;
        }
    }

    else if (Player == enGameChoice::Secissor)
    {
        if (Computer == enGameChoice::Paper)
        {
            cout << "Player";
            cout << system("color 2f"); ;
            PlayerWonTimes++;
        }
        else if (Computer == enGameChoice::Secissor)
        {
            cout << "No Winner";
            cout << system("color 6f");
            DrawTimes++;
        }
        else if (Computer == enGameChoice::Stone)
        {
            cout << "Computer";
            cout << system("color 4f");
            Beep(750, 300);
            CopmuterWonTimes++;
        }
    }
}

void PrintEnumChoice(enGameChoice EnChoice)
{
    if (EnChoice == enGameChoice::Paper)
        cout << "Paper\n";

    else if (EnChoice == enGameChoice::Secissor)
        cout << "Secissor\n";

    else
        cout << "Stone\n";
}

void ShowRoundDetails(int& Number, int& PlayerWonTimes, int& CopmuterWonTimes, int& DrawTimes)
{
    int PlChoiceInt;
    enGameChoice CoChoice;

    cout << "Round [" << Number << "]" << " begins : \n";
    cout << "\nYour Choice :  1[Stone] , 2[Paper] , 3[Secissor] ";

    cin >> PlChoiceInt;
    enGameChoice PlchoiceEnum = (enGameChoice)PlChoiceInt;
    CoChoice = (enGameChoice)RandomNumber(1, 3);

    cout << "\n____________________Round [" << Number << "]" << "____________________\n";
    cout << "\nPlayer Choice : "; PrintEnumChoice(PlchoiceEnum);
    cout << "\nComputer Choice : "; PrintEnumChoice(CoChoice);
    cout << "\nRound Winner : ["; WhoWin(PlchoiceEnum, CoChoice, PlayerWonTimes, CopmuterWonTimes, DrawTimes); cout << "]";
    cout << "\n_________________________________________________\n";

}

bool PlayAgain()
{
    char PlayAgain;

    cout << "\n                               Do You Want To Play Again? [Y] , [N]";
    cin >> PlayAgain;

    if (PlayAgain == 'Y' || PlayAgain == 'y')
    {
        return true;
        system("color 0f");
    }
    else if (PlayAgain == 'N' || PlayAgain == 'n')
        return false;

    return false;
}

void FinalWinner(int& x, int& y, int& z)
{
    if ((x > y && y > z) || (x > z && z > y))
        cout << "Player 1";
    else if ((y > x && x > z) || (y > z && z > x))
        cout << "Computer";
    else if ((z > y && y > x) || (z > x && x > y))
        cout << "No Winner";
    else if ((x == y))
        cout << "No Winner";
    else if (y == z)
    {
        if (x > y)
            cout << "Player";
        else
            cout << "Computer";
    }
    else if (x == z)
    {
        if (y > x)
            cout << "Computer";
        else
            cout << "Player";
    }
}



void GameOverScreen(int GameRounds, int PlayerWonTimes, int CopmuterWonTimes, int DrawTimes)
{

    cout << "\n                               _________________________________________________________\n";
    cout << "\n                                                  +++ Game Over +++                     \n";
    cout << "                               _________________________________________________________\n";


    cout << "\n                               _____________________[Game Results]______________________\n";
    cout << "\n                               Game Rounds        : " << GameRounds;
    cout << "\n                               Player 1 Won Times : " << PlayerWonTimes;
    cout << "\n                               Computer Won Times : " << CopmuterWonTimes;
    cout << "\n                               Draw Times         : " << DrawTimes;
    cout << "\n                               Final Winner       : "; FinalWinner(PlayerWonTimes, CopmuterWonTimes, DrawTimes);
    cout << "\n                               _________________________________________________________\n";

}

void StartGame(int& PlayerWonTimes, int& CopmuterWonTimes, int& DrawTimes)
{

    do
    {
        int RoundsToPlay = HowManyRounds("Please Enter How Many Rounds To Play\n");

        for (int i = 1; i <= RoundsToPlay; i++)
        {
            ShowRoundDetails(i, PlayerWonTimes, CopmuterWonTimes, DrawTimes);
        }

        GameOverScreen(RoundsToPlay, PlayerWonTimes, CopmuterWonTimes, DrawTimes);
        cout << "\n";

        PlayerWonTimes = 0, CopmuterWonTimes = 0, DrawTimes = 0;

    } while (PlayAgain());

}

int main()
{

    srand((unsigned)time(NULL));

    int PlayerWonTimes = 0, CopmuterWonTimes = 0, DrawTimes = 0;

    StartGame(PlayerWonTimes, CopmuterWonTimes, DrawTimes);

    return 0;
}