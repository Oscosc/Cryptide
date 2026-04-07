#include "Coordinates.h"

CubeCoord::CubeCoord() {}
CubeCoord::CubeCoord(int q, int r, int s) : q(q), r(r), s(s) {}

CubeCoord CubeCoord::TopLeft()  { return CubeCoord(q-1, r,   s+1); }
CubeCoord CubeCoord::TopTop()   { return CubeCoord(q,   r-1, s+1); }
CubeCoord CubeCoord::TopRight() { return CubeCoord(q+1, r-1, s  ); }
CubeCoord CubeCoord::BotLeft()  { return CubeCoord(q-1, r+1, s  ); }
CubeCoord CubeCoord::BotBot()   { return CubeCoord(q,   r+1, s-1); }
CubeCoord CubeCoord::BotRight() { return CubeCoord(q+1, r,   s-1); }

OddQCoord CubeCoord::oddQ() {
    return {q, r + (q - (q & 1)) / 2};
}


OddQCoord::OddQCoord() {}
OddQCoord::OddQCoord(int x, int y) : x(x), y(y) {}

OddQCoord OddQCoord::TopLeft()  { return cube().TopLeft().oddQ(); }
OddQCoord OddQCoord::TopTop()   { return cube().TopTop().oddQ(); }
OddQCoord OddQCoord::TopRight() { return cube().TopRight().oddQ(); }
OddQCoord OddQCoord::BotLeft()  { return cube().BotLeft().oddQ(); }
OddQCoord OddQCoord::BotBot()   { return cube().BotBot().oddQ(); }
OddQCoord OddQCoord::BotRight() { return cube().BotRight().oddQ(); }

CubeCoord OddQCoord::cube() {
    int parity = x & 1;
    int r = y - (x - parity) / 2;
    return CubeCoord(x, r, -x-r);
}