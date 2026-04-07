#include "Clue.h"

Clue::Clue(int d, Terrain tA, Terrain tB, Territory tr, Structure s) :
    distance(d), terrainA(tA), terrainB(tB), territory(tr), structure(s)
{
}

bool Clue::containsTerrain(const std::vector<const Cell *> &nghb, Terrain terrain)
{
    for (const Cell* c : nghb) {
        if (c->terrain == terrain) return true;
    }
    return false;
}

bool Clue::containsTerritory(const std::vector<const Cell *> &nghb, Territory territory)
{
    for (const Cell* c : nghb) {
        if (c->territory == territory) return true;
    }
    return false;
}

bool Clue::containsStructure(const std::vector<const Cell *> &nghb, Structure structure)
{
    for (const Cell* c : nghb) {
        if (c->structure.is(structure)) return true;
    }
    return false;
}

Clue operator!(const Clue &clue)
{
    Clue newClue = clue;
    newClue.neg = !clue.neg;
    return newClue;
}

std::ostream &operator<<(std::ostream &os, const Clue &clue)
{
    if (clue.neg) os << "NOT ";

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
            if(clue.territory != Territory::None) os << "Within, or up to 2 cells of, a "
                << TERRITORY_NAMES[static_cast<int>(clue.territory)] << "'s territory.";
            else os << "Within, or up to 2 cells of, a " << clue.structure.name() << ".";
            break;
        }
        case 3: os << "Within, or up to 3 cells of, a " << clue.structure.name(); break;
        default : os << "Clue is not correct, verify instance.";
    }
    return os;
}
