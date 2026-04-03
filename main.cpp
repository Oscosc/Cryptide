#include "HexGrid.h"
#include "Cell.h"
#include "GameStatics.h"

Cell indexMapping(int x, int y, int width, int height) {
    return Cell((Terrain)((x+y) % 5));
}

int main()
{
    auto line1 = Board6.concatHorizontaly(Board5);
    auto line2 = Board3.concatHorizontaly(Board4);
    auto line3 = Board2.concatHorizontaly(Board1);

    auto finalBoard = line1.concatVerticaly(line2.concatVerticaly(line3));

    std::cout << finalBoard;

    std::cout << ForestOrSwamp << std::endl;
    std::cout << OneToAnimals << std::endl;
    std::cout << OneToLake << std::endl;
    std::cout << TwoToAbandonedCamp << std::endl;
    std::cout << TwoToBear << std::endl;
    std::cout << ThreeToBlack << std::endl;

    return 0;
}