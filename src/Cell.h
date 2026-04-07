#pragma once

#include <iostream>
#include <string>

extern const std::string TERRAIN_NAMES[6];
extern const std::string TERRITORY_NAMES[6];
extern const std::string COLOR_NAMES[6];
extern const std::string TYPE_NAMES[6];


enum class Terrain { None, Lake, Mountain, Forest, Swamp, Desert };
enum class Territory { None, Puma, Bear, Both };


struct Structure {

    enum class Color { None, Blue, Green, White, Black };
    enum class Type  { None, StandingStone, AbandonedCamp };

    Color color;
    Type type;

    Structure();
    Structure(Color c, Type t);
    
    bool is(const Structure& other) const;

    const std::string name() const;

    friend bool operator==(const Structure& lhs, const Structure& rhs);
    friend bool operator!=(const Structure& lhs, const Structure& rhs);
    
    static const Structure EMPTY;
};


class Cell
{
public:
    int value = 0;
    
    Terrain terrain;
    Territory territory;
    Structure structure;

    Cell();
    Cell(Terrain terrain);
    Cell(Terrain terrain, Territory territory);

    friend std::ostream& operator<<(std::ostream& os, const Cell& cell);

    std::string colorCode() const;

};