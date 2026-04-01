#include "HexGrid.h"

int indexMapping(int x, int y, int width, int height) {
    return y * width + x;
}

int main()
{
    HexGrid<int, 12, 9> grid(indexMapping);
    std::cout << grid;
    OddQCoord ref = {5, 5};
    OddQCoord point;
    
    point = ref.TopLeft();
    std::cout << "top left element of     " << 5 * 12 + 5 << " is " << point.x + 12 * point.y << "\n";
    point = ref.TopTop();
    std::cout << "top element of          " << 5 * 12 + 5 << " is " << point.x + 12 * point.y << "\n";
    point = ref.TopRight();
    std::cout << "top right element of    " << 5 * 12 + 5 << " is " << point.x + 12 * point.y << "\n";
    point = ref.BotLeft();
    std::cout << "bottom left element of  " << 5 * 12 + 5 << " is " << point.x + 12 * point.y << "\n";
    point = ref.BotBot();
    std::cout << "bottom element of       " << 5 * 12 + 5 << " is " << point.x + 12 * point.y << "\n";
    point = ref.BotRight();
    std::cout << "bottom right element of " << 5 * 12 + 5 << " is " << point.x + 12 * point.y << "\n";

    return 0;
}