#pragma once

#include "Cell.h"
#include "Clue.h"
#include "HexGrid.h"

// ------------------------------------------------------------------
// 6 PLATEAUX DE BASE A COMBINER (NOMBRE EN HAUT A DROITE)
// ------------------------------------------------------------------


extern HexGrid<Cell, 6, 3> Board1;
extern HexGrid<Cell, 6, 3> Board2;
extern HexGrid<Cell, 6, 3> Board3;
extern HexGrid<Cell, 6, 3> Board4;
extern HexGrid<Cell, 6, 3> Board5;
extern HexGrid<Cell, 6, 3> Board6;

extern HexGrid<Cell, 6, 3> BOARDS[];


// ------------------------------------------------------------------
// INDICES POSSIBLES (POSITIFS SEULEMENT)
// ------------------------------------------------------------------

/* --- DANS UN TYPE DE TERRAIN PARMIS DEUX --- */
extern Clue ForestOrDesert;
extern Clue ForestOrLake;
extern Clue ForestOrSwamp;
extern Clue ForestOrMountain;
extern Clue DesertOrLake;
extern Clue DesertOrSwamp;
extern Clue DesertOrMountain;
extern Clue LakeOrSwamp;
extern Clue LakeOrMountain;
extern Clue SwampOrMountain;


/* --- DANS OU A UNE CASE D'UN TYPE DE TERRAIN --- */
extern Clue OneToForest;
extern Clue OneToDesert;
extern Clue OneToLake;
extern Clue OneToSwamp;
extern Clue OneToMountain;


/* --- DANS OU A UNE CASE D'UN TERRITOIRE ANIMAL --- */
extern Clue OneToAnimals;


/* --- DANS OU JUSQU'A 2 CASES D'UN TYPE DE STRUCTURE --- */
extern Clue TwoToStandingStone;
extern Clue TwoToAbandonedCamp;


/* --- DANS OU JUSQU'A 2 CASES D'UN TYPE DE TERRITOIRE --- */
extern Clue TwoToPuma;
extern Clue TwoToBear;


/* --- DANS OU JUSQU'A 3 CASES D'UNE STRUCTURE DE COULEUR --- */
extern Clue ThreeToBlue;
extern Clue ThreeToGreen;
extern Clue ThreeToWhite;
extern Clue ThreeToBlack;

/* -- LISTE DE TOUS LES INDICES POSSIBLES --- */
extern const Clue ALL_POSITIVES_CLUES[];
extern const Clue ALL_NEGATIVES_CLUES[];
extern const Clue ALL_CLUES[];