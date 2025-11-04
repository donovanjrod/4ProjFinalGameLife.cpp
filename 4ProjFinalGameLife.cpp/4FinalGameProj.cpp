// 4ProjFinalGameLife.cpp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream> // for cout, cin
#include <fstream> // for file input/output GridFile
#include <sstream> //stringstream
#include <stdlib.h> // rand()
#include <Windows.h> // for Sleep() function

using std::cout; // std:: output
using std::cin; // std:: input
using std::string; //string series store cin/cout
using std::getline; // string getline function

// Constants
const char ALIVE = 'X'; // 'X' alive character
const char NOTALIVE = ' '; // space dead char
const int PROB_ALIVE = 1; // Probability out of 10
const char SWITCH = 'R'; // 'R' to run nonstop, 'S' to stop after each generation
const int DEFAULT_ROWS = 30;  //default rows
const int DEFAULT_COLUMNS = 80; //default columns
const int SLEEP_TIME = 100; // Sleep time in milliseconds
const int MAX_COUNTER = 25; // Regenerate random grid after 25 generations

// Function Prototypes
char lifeIsRandom(); // Randomly decide if alive or not
char** makeStartingGrid(int rows, int columns); // random string grid
void deleteGrid(char** grid, int rows); // delete grid
void showGrid(char** grid, int rows, int columns); //display user grid
char** makeNextGen(char** current, int rows, int columns); // make next generation
char checkSquare(char** current, int x, int y, int maxX, int maxY); // check rules for a single square
char** barGrid(int rows, int columns); // make a "bar" grid (not used but left for options)
char** readInAGrid(string filePath, int& rows, int& columns); //read grid from CSV file
bool writeGridToFile(char** grid, string filePath, int rows, int columns); //save grid to CSV file
char** userInputGrid(int& rows, int& columns); // allow user to type a grid manually
void menuSelect(char**& grid, int& rows, int& columns); // menu to select starting grid

// Main Program
int main()
{
    srand((unsigned)time(NULL)); // Seed the random number generator

    while (true) { // Main loop for restarting the game
        int ROWS = DEFAULT_ROWS;
        int COLUMNS = DEFAULT_COLUMNS;
        char** currentGrid = nullptr; // pointer to the grid
        int counter = 0; // counter for generations

        menuSelect(currentGrid, ROWS, COLUMNS); // user select start grid

        while (true) { //main loop program
            system("cls");
            showGrid(currentGrid, ROWS, COLUMNS); // display grid function
            Sleep(SLEEP_TIME); //time inbeetween generations

            char** nextGen = makeNextGen(currentGrid, ROWS, COLUMNS); // make next generation
            deleteGrid(currentGrid, ROWS); // delete old grid
            currentGrid = nextGen; // update current grid

            if (SWITCH == 'S') { // if 'S' switch to stop
                cout << "\nPress Enter to continue, or 'x' to exit to main menu: "; //user input choice grid menu
                char exit = getchar(); // user input
                if (exit == 'x' || exit == 'X') { // exit main menu
                    deleteGrid(currentGrid, ROWS);
                    break; // exit to main menu
                }
            }

            counter++; // increment counter
            if (counter > MAX_COUNTER) { // if counter exceeds max
                counter = 0;
                deleteGrid(currentGrid, ROWS); //delete if counter > max
                currentGrid = makeStartingGrid(ROWS, COLUMNS); // regenerate random grid
            }
        }

        char restart;
        cout << "\nDo you want to play again? (y/n): ";
        cin >> restart;
        cin.ignore();
        if (restart != 'y' && restart != 'Y') {
            break;
        }
    }

    cout << "Thanks for playing Conway's Game of Life!\n";
    return 0;
}

// Menu to select starting grid
void menuSelect(char**& grid, int& rows, int& columns) {
    int choice = 0;

    while (true) {
        cout << "\n====== Conway's Game of Life ======\n";
        cout << "1. Load grid from CSV file\n";
        cout << "2. Use default random grid\n";
        cout << "3. Enter grid manually (row by row)\n";
        cout << "Enter your choice (1-3): ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string filename;
            cout << "Enter the CSV filename (e.g., SampleGrid.csv): ";
            getline(cin, filename);
            grid = readInAGrid(filename, rows, columns);
            break;
        }
        else if (choice == 2) {
            rows = DEFAULT_ROWS;
            columns = DEFAULT_COLUMNS;
            grid = makeStartingGrid(rows, columns);
            break;
        }
        else if (choice == 3) {
            grid = userInputGrid(rows, columns);
            break;
        }
        else {
            cout << "Invalid choice. Please enter 1, 2, or 3.\n";
        }
    }
}

// Reads a grid from a CSV file
char** readInAGrid(string filePath, int& rows, int& columns) {
    std::ifstream input(filePath);
    if (!input) {
        cout << "Error opening file. Using default empty grid.\n";
        rows = DEFAULT_ROWS;
        columns = DEFAULT_COLUMNS;
        return makeStartingGrid(rows, columns);
    }

    string line;
    if (getline(input, line)) {
        std::stringstream ss(line);
        string temp;
        getline(ss, temp, ',');
        rows = stoi(temp);
        getline(ss, temp, ',');
        columns = stoi(temp);
    }

    char** grid = new char* [rows];
    for (int r = 0; r < rows; r++) {
        grid[r] = new char[columns];
        for (int c = 0; c < columns; c++) {
            grid[r][c] = NOTALIVE;
        }
    }

    int currentRow = 0;
    while (getline(input, line) && currentRow < rows) {
        std::stringstream ss(line);
        string cell;
        int currentColumn = 0;

        while (getline(ss, cell, ',') && currentColumn < columns) {
            if (!cell.empty() && cell[0] != ' ') {
                grid[currentRow][currentColumn] = ALIVE;
            }
            else {
                grid[currentRow][currentColumn] = NOTALIVE;
            }
            currentColumn++;
        }
        currentRow++;
    }

    return grid;
}

// Allows the user to type a grid manually
char** userInputGrid(int& rows, int& columns) {
    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> columns;
    cin.ignore();

    char** grid = new char* [rows];
    for (int r = 0; r < rows; r++) {
        grid[r] = new char[columns];
        cout << "Enter row " << r + 1 << " with " << columns << " characters (X for alive, space for dead): ";
        string line;
        getline(cin, line);

        for (int c = 0; c < columns; c++) {
            if (c < line.length() && (line[c] == 'X' || line[c] == 'x')) {
                grid[r][c] = ALIVE;
            }
            else {
                grid[r][c] = NOTALIVE;
            }
        }
    }
    return grid;
}

// Makes a starting grid randomly
char** makeStartingGrid(int rows, int columns) {
    char** outval = new char* [rows];
    for (int i = 0; i < rows; i++) {
        outval[i] = new char[columns];
        for (int j = 0; j < columns; j++) {
            outval[i][j] = lifeIsRandom();
        }
    }
    return outval;
}

// Makes a "bar" grid (not used but left for options)
char** barGrid(int rows, int columns) {
    char** outval = new char* [rows];
    for (int i = 0; i < rows; i++) {
        outval[i] = new char[columns];
        for (int j = 0; j < columns; j++) {
            if (i == rows / 2 && j >= columns / 4 && j < 3 * columns / 4) {
                outval[i][j] = ALIVE;
            }
            else {
                outval[i][j] = NOTALIVE;
            }
        }
    }
    return outval;
}

// Function to generate next generation
char** makeNextGen(char** current, int rows, int columns) {
    char** outval = new char* [rows];
    for (int i = 0; i < rows; i++) {
        outval[i] = new char[columns];
        for (int j = 0; j < columns; j++) {
            outval[i][j] = checkSquare(current, i, j, rows, columns);
        }
    }
    return outval;
}

// Check rules for a single square
char checkSquare(char** current, int x, int y, int maxX, int maxY) {
    int count = 0;
    bool isAlive = current[x][y] == ALIVE;
    if (isAlive) {
        count--; // Don't count yourself
    }

    for (int r = x - 1; r <= x + 1; r++) {
        if (r >= 0 && r < maxX) {
            for (int c = y - 1; c <= y + 1; c++) {
                if (c >= 0 && c < maxY) {
                    if (current[r][c] == ALIVE) {
                        count++;
                    }
                }
            }
        }
    }

    if ((count == 2 && isAlive) || count == 3) {
        return ALIVE;
    }
    return NOTALIVE;
}

// Display the grid
void showGrid(char** grid, int rows, int columns) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            cout << grid[r][c];
        }
        cout << '\n';
    }
}

// Delete a dynamically allocated grid
void deleteGrid(char** grid, int rows) {
    for (int i = 0; i < rows; i++) {
        delete[] grid[i];
    }
    delete[] grid;
}

// Randomly decide if alive or not
char lifeIsRandom() {
    int value = 1 + (rand() % 10);
    if (value <= PROB_ALIVE) {
        return ALIVE;
    }
    return NOTALIVE;
}

// Save the current grid to a file (optional extra feature)
bool writeGridToFile(char** grid, string filePath, int rows, int columns) {
    std::ofstream output(filePath);
    if (!output) {
        return false;
    }

    output << rows << "," << columns << "\n";
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            output << (grid[r][c] == ALIVE ? 'X' : ' ');
            if (c < columns - 1)
                output << ",";
        }
        output << "\n";
    }
    return true;
}

