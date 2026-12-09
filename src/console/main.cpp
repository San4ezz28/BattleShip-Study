#include <iostream>
#include <array>

const int kBoardSize = 10;

using Grid = std::array<std::array<char, kBoardSize>, kBoardSize>;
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
        std::cout <<grid[j][i]<<' ';
        }

        std::cout <<"\n";

    }


}

Grid makeEmptyGrid(void) {
    Grid grid;

        for (int row = 0; row < kBoardSize; row++) {

        for (int col = 0; col< kBoardSize; col++) {
            grid[row][col] = '.';

        }
    }
    return grid;

}
int main()
{

    Grid grid = makeEmptyGrid();
    
    grid[0][0] = '#';
    grid[4][1] = '#';

    printGrid(grid);

    return 0;
}
