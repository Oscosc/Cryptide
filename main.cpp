#include "HexGrid.h"
#include "Cell.h"
#include "GameStatics.h"
#include "Parser.h"

void indexMapping(Cell& cell, int x, int y) {
    cell.value = y * 100 + x;
}

int main()
{
    auto line1 = Board6.concatHorizontaly(Board5);
    auto line2 = Board3.concatHorizontaly(Board4);
    auto line3 = Board2.invert().concatHorizontaly(Board1);

    auto finalBoard = line1.concatVerticaly(line2.concatVerticaly(line3));

    finalBoard.map(indexMapping);

    std::cout << finalBoard;

    auto nghbs = finalBoard.neighborhood(OddQCoord(5, 7).cube(), 1);
    for (const Cell* c : nghbs)
        std::cout << c->value << " : " << TERRAIN_NAMES[static_cast<int>(c->terrain)] << ",\t"
            << TERRITORY_NAMES[static_cast<int>(c->territory)] << std::endl;

    Clue test = !TwoToBear;
    bool testResult = match(OddQCoord(5, 7).cube(), test, finalBoard);
    std::cout << "Does 705 is " << test << " ? " << (testResult ? "YES" : "NO") << std::endl;

    //auto parsed = ReadConfiguration("A_65342R1_4D1w19b18W14d12g2B15G15");

    return 0;
}