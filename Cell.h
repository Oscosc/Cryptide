#pragma once

#include <iostream>

enum Terrain {
    Lake,
    Mountain,
    Forest,
    Swamp,
    Desert
};

enum Territory {
    None,
    Puma,
    Bear
};

struct Structure {
    enum Color { Blue, Green, White, Black };
    enum Type  { None, StandingStone, AbandonedCamp};

    Color color;
    Type type;
};
const Structure EMPTY = {Structure::Color::Blue, Structure::Type::None};

/**
 * @brief Class representing a Hex cell of Cryptide board.
 * This class contains informations about what the cell contains,
 * such as terrain, animals, player's pawns, etc...
 * 
 */
class Cell
{
public:
    
    Terrain terrain = Lake;
    Territory territory;
    Structure structure;

    Cell() {}
    Cell(Terrain terrain) : terrain(terrain) {}

    friend std::ostream& operator<<(std::ostream& os, const Cell& cell) {
        os << "\033[" << cell.colorCode() << "m" << cell.value() <<"\033[m ";
        return os;
    }

    int colorCode() const {
        switch(terrain) {
            case Lake:      return 36;
            case Mountain : return 33;
            case Forest :   return 92;
            case Swamp :    return 95;
            case Desert :   return 93;
        }
        return 0;
    }

    int value() const { return 0; }

private:
};