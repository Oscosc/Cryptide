#pragma once

#include <iostream>

enum class Terrain {
    None,
    Lake,
    Mountain,
    Forest,
    Swamp,
    Desert
};
const std::string TERRAIN_NAMES[6] =
    {"None", "Lake", "Mountain", "Forest", "Swamp", "Desert"};

enum class Territory {
    None,
    Puma,
    Bear,
    Both
};
const std::string TERRITORY_NAMES[6] =
    {"None", "Puma", "Bear", "Animal"};


const std::string COLOR_NAMES[6] = {"None", "Blue", "Green", "White", "Black"};
const std::string TYPE_NAMES[6] = {"Structure", "Standing stone", "Abandonned camp"};
struct Structure {
    enum class Color { None, Blue, Green, White, Black };
    enum class Type  { None, StandingStone, AbandonedCamp };

    Color color;
    Type type;

    Structure() {}
    Structure(Color c, Type t) : color(c), type(t) {}

    const std::string name() const {
        return COLOR_NAMES[static_cast<int>(color)] + " " + TYPE_NAMES[static_cast<int>(type)];
    }
};
const Structure EMPTY = {Structure::Color::None, Structure::Type::None};

/**
 * @brief Class representing a Hex cell of Cryptide board.
 * This class contains informations about what the cell contains,
 * such as terrain, animals, player's pawns, etc...
 * 
 */
class Cell
{
public:
    
    Terrain terrain = Terrain::Lake;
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
            case Terrain::Lake:      return 36;
            case Terrain::Mountain : return 33;
            case Terrain::Forest :   return 92;
            case Terrain::Swamp :    return 95;
            case Terrain::Desert :   return 93;
        }
        return 0;
    }

    int value() const { return 0; }

private:
};