#pragma once

#include "Cell.h"
#include "Clue.h"
#include "HexGrid.h"

// ------------------------------------------------------------------
// 6 PLATEAUX DE BASE A COMBINER (NOMBRE EN HAUT A DROITE)
// ------------------------------------------------------------------


HexGrid<Cell, 6, 3> Board1({
    {Cell(Terrain::Lake),     Cell(Terrain::Swamp),    Cell(Terrain::Swamp)},
    {Cell(Terrain::Lake),     Cell(Terrain::Swamp),    Cell(Terrain::Swamp)},
    {Cell(Terrain::Lake),     Cell(Terrain::Lake),     Cell(Terrain::Desert)},
    {Cell(Terrain::Lake),     Cell(Terrain::Desert),   Cell(Terrain::Desert, Territory::Bear)},
    {Cell(Terrain::Forest),   Cell(Terrain::Forest),   Cell(Terrain::Desert, Territory::Bear)},
    {Cell(Terrain::Forest),   Cell(Terrain::Forest),   Cell(Terrain::Forest, Territory::Bear)}
});


HexGrid<Cell, 6, 3> Board2({
    {Cell(Terrain::Swamp, Territory::Puma),    Cell(Terrain::Swamp),    Cell(Terrain::Swamp)},
    {Cell(Terrain::Forest, Territory::Puma),   Cell(Terrain::Swamp),    Cell(Terrain::Mountain)},
    {Cell(Terrain::Forest, Territory::Puma),   Cell(Terrain::Forest),   Cell(Terrain::Mountain)},
    {Cell(Terrain::Forest),   Cell(Terrain::Desert),   Cell(Terrain::Mountain)},
    {Cell(Terrain::Forest),   Cell(Terrain::Desert),   Cell(Terrain::Mountain)},
    {Cell(Terrain::Forest),   Cell(Terrain::Desert),   Cell(Terrain::Desert)}
});


HexGrid<Cell, 6, 3> Board3({
    {Cell(Terrain::Swamp),    Cell(Terrain::Swamp, Territory::Puma),    Cell(Terrain::Mountain, Territory::Puma)},
    {Cell(Terrain::Swamp),    Cell(Terrain::Swamp, Territory::Puma),    Cell(Terrain::Mountain)},
    {Cell(Terrain::Forest),   Cell(Terrain::Forest),   Cell(Terrain::Mountain)},
    {Cell(Terrain::Forest),   Cell(Terrain::Mountain), Cell(Terrain::Mountain)},
    {Cell(Terrain::Forest),   Cell(Terrain::Lake),     Cell(Terrain::Lake)},
    {Cell(Terrain::Lake),     Cell(Terrain::Lake),     Cell(Terrain::Lake)}
});


HexGrid<Cell, 6, 3> Board4({
    {Cell(Terrain::Desert),   Cell(Terrain::Desert),   Cell(Terrain::Desert)},
    {Cell(Terrain::Desert),   Cell(Terrain::Desert),   Cell(Terrain::Desert)},
    {Cell(Terrain::Mountain), Cell(Terrain::Mountain), Cell(Terrain::Desert)},
    {Cell(Terrain::Mountain), Cell(Terrain::Lake),     Cell(Terrain::Forest)},
    {Cell(Terrain::Mountain), Cell(Terrain::Lake),     Cell(Terrain::Forest)},
    {Cell(Terrain::Mountain), Cell(Terrain::Lake, Territory::Puma),     Cell(Terrain::Forest, Territory::Puma)}
});


HexGrid<Cell, 6, 3> Board5({
    {Cell(Terrain::Swamp),    Cell(Terrain::Swamp),    Cell(Terrain::Desert)},
    {Cell(Terrain::Swamp),    Cell(Terrain::Desert),   Cell(Terrain::Desert)},
    {Cell(Terrain::Swamp),    Cell(Terrain::Desert),   Cell(Terrain::Lake)},
    {Cell(Terrain::Mountain), Cell(Terrain::Lake),     Cell(Terrain::Lake)},
    {Cell(Terrain::Mountain), Cell(Terrain::Mountain), Cell(Terrain::Lake, Territory::Bear)},
    {Cell(Terrain::Mountain), Cell(Terrain::Mountain, Territory::Bear), Cell(Terrain::Lake, Territory::Bear)}
});


HexGrid<Cell, 6, 3> Board6({
    {Cell(Terrain::Desert, Territory::Bear),   Cell(Terrain::Mountain, Territory::Bear), Cell(Terrain::Mountain)},
    {Cell(Terrain::Desert),   Cell(Terrain::Mountain), Cell(Terrain::Lake)},
    {Cell(Terrain::Swamp),    Cell(Terrain::Swamp),    Cell(Terrain::Lake)},
    {Cell(Terrain::Swamp),    Cell(Terrain::Swamp),    Cell(Terrain::Lake)},
    {Cell(Terrain::Swamp),    Cell(Terrain::Forest),   Cell(Terrain::Lake)},
    {Cell(Terrain::Forest),   Cell(Terrain::Forest),   Cell(Terrain::Forest)}
});

HexGrid<Cell, 6, 3> BOARDS[] = {Board1, Board2, Board3, Board4, Board5, Board6};


// ------------------------------------------------------------------
// INDICES POSSIBLES (POSITIFS SEULEMENT)
// ------------------------------------------------------------------

/* --- DANS UN TYPE DE TERRAIN PARMIS DEUX --- */
Clue ForestOrDesert(0, Terrain::Forest, Terrain::Desert, Territory::None, Structure::EMPTY);
Clue ForestOrLake(0, Terrain::Forest, Terrain::Lake, Territory::None, Structure::EMPTY);
Clue ForestOrSwamp(0, Terrain::Forest, Terrain::Swamp, Territory::None, Structure::EMPTY);
Clue ForestOrMountain(0, Terrain::Forest, Terrain::Mountain, Territory::None, Structure::EMPTY);
Clue DesertOrLake(0, Terrain::Desert, Terrain::Lake, Territory::None, Structure::EMPTY);
Clue DesertOrSwamp(0, Terrain::Desert, Terrain::Swamp, Territory::None, Structure::EMPTY);
Clue DesertOrMountain(0, Terrain::Desert, Terrain::Mountain, Territory::None, Structure::EMPTY);
Clue LakeOrSwamp(0, Terrain::Lake, Terrain::Swamp, Territory::None, Structure::EMPTY);
Clue LakeOrMountain(0, Terrain::Lake, Terrain::Mountain, Territory::None, Structure::EMPTY);
Clue SwampOrMountain(0, Terrain::Swamp, Terrain::Mountain, Territory::None, Structure::EMPTY);


/* --- DANS OU A UNE CASE D'UN TYPE DE TERRAIN --- */
Clue OneToForest(1, Terrain::Forest, Terrain::None, Territory::None, Structure::EMPTY);
Clue OneToDesert(1, Terrain::Desert, Terrain::None, Territory::None, Structure::EMPTY);
Clue OneToLake(1, Terrain::Lake, Terrain::None, Territory::None, Structure::EMPTY);
Clue OneToSwamp(1, Terrain::Swamp, Terrain::None, Territory::None, Structure::EMPTY);
Clue OneToMountain(1, Terrain::Mountain, Terrain::None, Territory::None, Structure::EMPTY);


/* --- DANS OU A UNE CASE D'UN TERRITOIRE ANIMAL --- */
Clue OneToAnimals(1, Terrain::None, Terrain::None, Territory::Both, Structure::EMPTY);


/* --- DANS OU JUSQU'A 2 CASES D'UN TYPE DE STRUCTURE --- */
Clue TwoToStandingStone(2, Terrain::None, Terrain::None, Territory::None,
    Structure(Structure::Color::None, Structure::Type::StandingStone));
Clue TwoToAbandonedCamp(2, Terrain::None, Terrain::None, Territory::None,
    Structure(Structure::Color::None, Structure::Type::AbandonedCamp));


/* --- DANS OU JUSQU'A 2 CASES D'UN TYPE DE TERRITOIRE --- */
Clue TwoToPuma(2, Terrain::None, Terrain::None, Territory::Puma, Structure::EMPTY);
Clue TwoToBear(2, Terrain::None, Terrain::None, Territory::Bear, Structure::EMPTY);


/* --- DANS OU JUSQU'A 3 CASES D'UNE STRUCTURE DE COULEUR --- */
Clue ThreeToBlue(3, Terrain::None, Terrain::None, Territory::None,
    Structure(Structure::Color::Blue, Structure::Type::None));
Clue ThreeToGreen(3, Terrain::None, Terrain::None, Territory::None,
    Structure(Structure::Color::Green, Structure::Type::None));
Clue ThreeToWhite(3, Terrain::None, Terrain::None, Territory::None,
    Structure(Structure::Color::White, Structure::Type::None));
Clue ThreeToBlack(3, Terrain::None, Terrain::None, Territory::None,
    Structure(Structure::Color::Black, Structure::Type::None));


#define POSITIVE_CLUES_LIST \
    ForestOrDesert, ForestOrLake, ForestOrSwamp, ForestOrMountain, \
    DesertOrLake, DesertOrSwamp, DesertOrMountain, \
    LakeOrSwamp, LakeOrMountain, \
    SwampOrMountain, \
    OneToForest, OneToDesert, OneToLake, OneToSwamp, OneToMountain, \
    OneToAnimals, \
    TwoToStandingStone, TwoToAbandonedCamp, \
    TwoToPuma, TwoToBear, \
    ThreeToBlue, ThreeToGreen, ThreeToWhite, ThreeToBlack

#define NEGATIVE_CLUES_LIST \
    !ForestOrDesert, !ForestOrLake, !ForestOrSwamp, !ForestOrMountain, \
    !DesertOrLake, !DesertOrSwamp, !DesertOrMountain, \
    !LakeOrSwamp, !LakeOrMountain, \
    !SwampOrMountain, \
    !OneToForest, !OneToDesert, !OneToLake, !OneToSwamp, !OneToMountain, \
    !OneToAnimals, \
    !TwoToStandingStone, !TwoToAbandonedCamp, \
    !TwoToPuma, !TwoToBear, \
    !ThreeToBlue, !ThreeToGreen, !ThreeToWhite, !ThreeToBlack

const Clue ALL_POSITIVES_CLUES[] = { POSITIVE_CLUES_LIST };
const Clue ALL_NEGATIVES_CLUES[] = { NEGATIVE_CLUES_LIST };
const Clue ALL_CLUES[] = { POSITIVE_CLUES_LIST, NEGATIVE_CLUES_LIST };