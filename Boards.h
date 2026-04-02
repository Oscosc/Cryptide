#pragma once

#include "Cell.h"
#include "HexGrid.h"

HexGrid<Cell, 6, 3> Board1({
    {Cell(Lake),     Cell(Swamp),    Cell(Swamp)},
    {Cell(Lake),     Cell(Swamp),    Cell(Swamp)},
    {Cell(Lake),     Cell(Lake),     Cell(Desert)},
    {Cell(Lake),     Cell(Desert),   Cell(Desert)},
    {Cell(Forest),   Cell(Forest),   Cell(Desert)},
    {Cell(Forest),   Cell(Forest),   Cell(Forest)}
});

HexGrid<Cell, 6, 3> Board2({
    {Cell(Swamp),    Cell(Swamp),    Cell(Swamp)},
    {Cell(Forest),   Cell(Swamp),    Cell(Mountain)},
    {Cell(Forest),   Cell(Forest),   Cell(Mountain)},
    {Cell(Forest),   Cell(Desert),   Cell(Mountain)},
    {Cell(Forest),   Cell(Desert),   Cell(Mountain)},
    {Cell(Forest),   Cell(Desert),   Cell(Desert)}
});

HexGrid<Cell, 6, 3> Board3({
    {Cell(Swamp),    Cell(Swamp),    Cell(Mountain)},
    {Cell(Swamp),    Cell(Swamp),    Cell(Mountain)},
    {Cell(Forest),   Cell(Forest),   Cell(Mountain)},
    {Cell(Forest),   Cell(Mountain), Cell(Mountain)},
    {Cell(Forest),   Cell(Lake),     Cell(Lake)},
    {Cell(Lake),     Cell(Lake),     Cell(Lake)}
});

HexGrid<Cell, 6, 3> Board4({
    {Cell(Desert),   Cell(Desert),   Cell(Desert)},
    {Cell(Desert),   Cell(Desert),   Cell(Desert)},
    {Cell(Mountain), Cell(Mountain), Cell(Desert)},
    {Cell(Mountain), Cell(Lake),     Cell(Forest)},
    {Cell(Mountain), Cell(Lake),     Cell(Forest)},
    {Cell(Mountain), Cell(Lake),     Cell(Forest)}
});

HexGrid<Cell, 6, 3> Board5({
    {Cell(Swamp),    Cell(Swamp),    Cell(Desert)},
    {Cell(Swamp),    Cell(Desert),   Cell(Desert)},
    {Cell(Swamp),    Cell(Desert),   Cell(Lake)},
    {Cell(Mountain), Cell(Lake),     Cell(Lake)},
    {Cell(Mountain), Cell(Mountain), Cell(Lake)},
    {Cell(Mountain), Cell(Mountain), Cell(Lake)}
});

HexGrid<Cell, 6, 3> Board6({
    {Cell(Desert),   Cell(Mountain), Cell(Mountain)},
    {Cell(Desert),   Cell(Mountain), Cell(Lake)},
    {Cell(Swamp),    Cell(Swamp),    Cell(Lake)},
    {Cell(Swamp),    Cell(Swamp),    Cell(Lake)},
    {Cell(Swamp),    Cell(Forest),   Cell(Lake)},
    {Cell(Forest),   Cell(Forest),   Cell(Forest)}
});