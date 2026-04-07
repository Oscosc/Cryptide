#pragma once

#include "Cell.h"
#include "Coordinates.h"
#include "HexGrid.h"

#include <vector>

class Clue
{
public:

    int distance;

    Terrain terrainA;
    Terrain terrainB;
    Territory territory;
    Structure structure;

    bool neg = false;

    Clue(int d, Terrain tA, Terrain tB, Territory tr, Structure s);

    template<int WIDTH, int HEIGHT>
    bool match(CubeCoord coord, const HexGrid<Cell, WIDTH, HEIGHT>& grid) {
        auto nghb = grid.neighborhood(coord, distance);

        if(terrainA != Terrain::None && !containsTerrain(nghb, terrainA))
            return neg ? true : false;
        
        if(terrainB != Terrain::None && !containsTerrain(nghb, terrainA))
            return neg ? true : false;
        
        if(territory != Territory::None && !containsTerritory(nghb, territory))
            return neg ? true : false;
        
        if(structure != Structure::EMPTY && !containsStructure(nghb, structure))
            return neg ? true : false;

        return neg ? false : true;
    }

    friend Clue operator!(const Clue& clue);

    friend std::ostream& operator<<(std::ostream& os, const Clue& clue);

private:

    static bool containsTerrain(const std::vector<const Cell*>& nghb, Terrain terrain);
    static bool containsTerritory(const std::vector<const Cell*>& nghb, Territory territory);
    static bool containsStructure(const std::vector<const Cell*>& nghb, Structure structure);
};