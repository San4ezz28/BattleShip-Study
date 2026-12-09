#include <iostream>
#include <array>

const int kBoardSize = 10;

enum class Cell {
    Empty, 
    Ship,
    Hit,
    Miss
};



using Grid = std::array<std::array<Cell, kBoardSize>, kBoardSize>;

char toChar(Cell cell, bool showShips) {
    switch (cell){
        case Cell::Empty: return '.';

        case Cell::Ship: 
            if (showShips)
            {
                return '#';
            }
            return '.';
        
        case Cell::Hit: return 'X';
        case Cell::Miss: return 'o';
    
    }
    return '?';
}
void printGrid(const Grid& grid) {
    
    int rowNumber;
    std::cout <<' '<<' '<<' ';
    for (int col = 0; col<kBoardSize; col++) {
        std::cout << static_cast<char>('A' + col) <<' ';
    }
    std::cout <<"\n";
    for (int j = 0; j<kBoardSize; j++) {
        rowNumber = j + 1;

        if (rowNumber < 10) { std::cout << ' ';}
        std:: cout << rowNumber << ' ';
        for (int i = 0; i<kBoardSize; i++) {
        std::cout <<toChar(grid[j][i], true)<<' ';
        }

        std::cout <<"\n";

    }


}

Grid makeEmptyGrid(void) {
    Grid grid;

        for (int row = 0; row < kBoardSize; row++) {

        for (int col = 0; col< kBoardSize; col++) {
            grid[row][col] = Cell::Empty;

        }
    }
    return grid;

}
int main()
{

    Grid grid = makeEmptyGrid();
    
    grid[0][0] = Cell::Ship;
    grid[4][1] = Cell::Ship;

    printGrid(grid);

    return 0;
}
