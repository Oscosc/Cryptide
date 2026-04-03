#pragma once

#include "Cell.h"

class Clue
{
public:

    int distance;

    Terrain terrainA;
    Terrain terrainB;
    Territory territory;
    Structure structure;

    Clue(int d, Terrain tA, Terrain tB, Territory tr, Structure s)
        : distance(d), terrainA(tA), terrainB(tB), territory(tr), structure(s) {}

    friend std::ostream& operator<<(std::ostream& os, const Clue& clue) {
        switch (clue.distance) {
            case 0: os << "In a " << TERRAIN_NAMES[static_cast<int>(clue.terrainA)]
                       << " or a " << TERRAIN_NAMES[static_cast<int>(clue.terrainB)] << "."; break;
            case 1: {
                if (clue.terrainA != Terrain::None)  os << "In, or next to, a "
                    << TERRAIN_NAMES[static_cast<int>(clue.terrainA)] << ".";
                if (clue.territory != Territory::None) os << "In, or next to, an "
                    << TERRITORY_NAMES[static_cast<int>(clue.territory)] << "'s territory.";
                break;
            }
            case 2: {
                if(clue.territory != Territory::None) os << "Within, or up to 2 cells within, a "
                    << TERRITORY_NAMES[static_cast<int>(clue.territory)] << "'s territory.";
                else os << "Within, or up to 2 cells of, a " << clue.structure.name() << ".";
                break;
            }
            default : os << "Clue is not correct, verify instance.";
        }
        return os;
    }
};