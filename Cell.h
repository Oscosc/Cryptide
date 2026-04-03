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

    friend bool operator==(const Structure& lhs, const Structure& rhs) {
        return lhs.is(rhs) && rhs.is(lhs);
    }

    bool is(const Structure& other) const {
        // If other has color, need to be same color
        if(other.color != Color::None && other.color != color)
            return false;

        // If other has type, need to be same type
        if(other.type != Type::None && other.type != type)
            return false;
        
        return true;
    }

    const std::string name() const {
        std::string colorOut = (color == Color::None) ? "" : COLOR_NAMES[static_cast<int>(color)] + " ";
        return colorOut + TYPE_NAMES[static_cast<int>(type)];
    }
    
    static const Structure EMPTY;
};
const Structure Structure::EMPTY = {Structure::Color::None, Structure::Type::None};

/**
 * @brief Class representing a Hex cell of Cryptide board.
 * This class contains informations about what the cell contains,
 * such as terrain, animals, player's pawns, etc...
 * 
 */
class Cell
{
public:
    int value = 0; // TMP
    
    Terrain terrain = Terrain::Lake;
    Territory territory;
    Structure structure;

    Cell() {}
    Cell(Terrain terrain) : terrain(terrain) {}

    friend std::ostream& operator<<(std::ostream& os, const Cell& cell) {
        os << "\033[" << cell.colorCode() << "m" << std::setw(3) << cell.value <<"\033[m";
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

private:
};