#include "Cell.h"

#include <iomanip>

const std::string TERRAIN_NAMES[6] = {"None", "Lake", "Mountain", "Forest", "Swamp", "Desert"};

const std::string TERRITORY_NAMES[6] = {"None", "Puma", "Bear", "Animal"};

const std::string COLOR_NAMES[6] = {"None", "Blue", "Green", "White", "Black"};

const std::string TYPE_NAMES[6] = {"Structure", "Standing stone", "Abandonned camp"};

const Structure Structure::EMPTY = {Structure::Color::None, Structure::Type::None};

Structure::Structure()
{
}

Structure::Structure(Color c, Type t) : color(c), type(t)
{
}

bool Structure::is(const Structure &other) const
{
    // If other has color, need to be same color
    if(other.color != Color::None && other.color != color)
        return false;

    // If other has type, need to be same type
    if(other.type != Type::None && other.type != type)
        return false;
    
    return true;
}

const std::string Structure::name() const
{
    std::string colorOut = (color == Color::None) ? "" : COLOR_NAMES[static_cast<int>(color)] + " ";
    return colorOut + TYPE_NAMES[static_cast<int>(type)];
}

bool operator==(const Structure &lhs, const Structure &rhs)
{
    return lhs.is(rhs) && rhs.is(lhs);
}

bool operator!=(const Structure &lhs, const Structure &rhs)
{
    return !(lhs == rhs);
}

Cell::Cell() : terrain(Terrain::None), territory(Territory::None), structure(Structure::EMPTY)
{
}

Cell::Cell(Terrain terrain) : terrain(terrain), territory(Territory::None), structure(Structure::EMPTY)
{
}

Cell::Cell(Terrain terrain, Territory territory) : terrain(terrain), territory(territory), structure(Structure::EMPTY)
{
}

std::string Cell::colorCode() const
{
    std::string output;

    switch (territory) {
        case Territory::Bear: output += std::to_string(100) + ";"; break;
        case Territory::Puma: output += std::to_string(101) + ";"; break;
        default: break;
    }

    switch (terrain) {
        case Terrain::Lake:      output += std::to_string(36); break;
        case Terrain::Mountain : output += std::to_string(33); break;
        case Terrain::Forest :   output += std::to_string(92); break;
        case Terrain::Swamp :    output += std::to_string(95); break;
        case Terrain::Desert :   output += std::to_string(93); break;
        default: break;
    }

    return output;
}

std::ostream &operator<<(std::ostream &os, const Cell &cell)
{
    os << "\033[" << cell.colorCode() << "m" << std::setw(3) << cell.value <<"\033[m";
    return os;
}