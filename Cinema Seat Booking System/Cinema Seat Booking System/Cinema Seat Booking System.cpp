#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

const int ROW = 5;
const int COL = 4;
string Seats[3][ROW][COL];
string Movies[3] = {
    "Avengers: Endgame",
    "Inception",
    "The Dark Knight"
};
int Prices[3] = { 50, 40, 45 };

void InitSeats()
{
    srand((unsigned)time(0));
    for (int f = 0; f < 3; f++)
        for (int i = 0; i < ROW; i++)
            for (int j = 0; j < COL; j++)
                Seats[f][i][j] = (rand() % 3 == 0) ? "X" : "-";
}

void DisplaySeats(int film)
{
    cout << "\n\n===== " << Movies[film] << " =====\n";
    cout << "Price: " << Prices[film] << " SAR\n";
    cout << "     |______ Display Screen ______|\n\n\t";
    for (int j = 0; j < COL; j++) cout << "C" << j + 1 << "\t";
    cout << "\n";
    for (int i = 0; i < ROW; i++)
    {
        cout << "R" << i + 1 << "\t";
        for (int j = 0; j < COL; j++) cout << Seats[film][i][j] << "\t";
        cout << "\n";
    }
}

bool ReserveSeat(int film, int r, int c)
{
    if (r < 0 || r >= ROW || c < 0 || c >= COL)
    {
        cout << "\n[Error: Invalid location]\n";
        return false;
    }
    if (Seats[film][r][c] == "-")
    {
        Seats[film][r][c] = "Y";
        cout << "\n[Success: Seat reserved]\n";
        return true;
    }
    else
    {
        cout << "\n[Failed: Seat already taken]\n";
        return false;
    }
}

void PrintTicket(int film, int r, int c)
{
    cout << "\n==============================\n";
    cout << "        CINEMA TICKET\n";
    cout << "==============================\n";
    cout << "Movie: " << Movies[film] << "\n";
    cout << "Seat : R" << r + 1 << " - C" << c + 1 << "\n";
    cout << "Price: " << Prices[film] << " SAR\n";
    cout << "Status: Confirmed\n";
    cout << "==============================\n\n";
}

int main()
{
    InitSeats();
    while (true)
    {
        cout << "\n======= Cinema System =======\n";
        for (int i = 0; i < 3; i++) cout << i + 1 << ". " << Movies[i] << "\n";
        cout << "0. Exit\n";
        cout << "Choose a movie: ";
        int choice;
        if (!(cin >> choice)) break;
        if (choice == 0) break;
        if (choice < 1 || choice > 3)
        {
            cout << "\nInvalid choice!\n";
            continue;
        }
        int film = choice - 1;
        DisplaySeats(film);
        cout << "\nChoose seat to reserve:\n";
        int r, c;
        cout << "Row (1-" << ROW << "): ";
        if (!(cin >> r)) break;
        cout << "Column (1-" << COL << "): ";
        if (!(cin >> c)) break;
        if (ReserveSeat(film, r - 1, c - 1)) PrintTicket(film, r - 1, c - 1);
        cout << "\nDo you want to reserve another seat? (y/n): ";
        char again;
        cin >> again;
        if (again == 'n' || again == 'N') break;
    }
    cout << "\nGoodbye!\n";
    return 0;
}
