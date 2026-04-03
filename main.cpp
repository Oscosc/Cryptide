#include "HexGrid.h"
#include "Cell.h"
#include "GameStatics.h"

void indexMapping(Cell& cell, int x, int y) {
    cell.value = y * 100 + x;
}

int main()
{
    auto line1 = Board6.concatHorizontaly(Board5);
    auto line2 = Board3.concatHorizontaly(Board4);
    auto line3 = Board2.concatHorizontaly(Board1);

    auto finalBoard = line1.concatVerticaly(line2.concatVerticaly(line3));

    finalBoard.map(indexMapping);

    std::cout << finalBoard;

    for (auto clue : ALL_POSITIVES_CLUES)
        std::cout << clue << std::endl;

    auto nghbs = finalBoard.neighborhood(OddQCoord(5, 5).cube(), 1);
    for (const Cell* c : nghbs)
        std::cout << c->value << " : " << TERRAIN_NAMES[static_cast<int>(c->terrain)] << std::endl;

    Clue test = !ThreeToBlue;
    bool testResult = match(OddQCoord(5, 5).cube(), test, finalBoard);
    std::cout << "Does 505 is " << test << " ? " << (testResult ? "YES" : "NO") << std::endl;

    return 0;
}