#pragma once

struct OddQCoord;

struct CubeCoord {
    int q, r, s;

    CubeCoord();
    CubeCoord(int q, int r, int s);

    CubeCoord TopLeft();
    CubeCoord TopTop();
    CubeCoord TopRight();
    CubeCoord BotLeft();
    CubeCoord BotBot();
    CubeCoord BotRight();

    OddQCoord oddQ();
};

struct OddQCoord {
    int x, y;

    OddQCoord();
    OddQCoord(int x, int y);

    OddQCoord TopLeft();
    OddQCoord TopTop();
    OddQCoord TopRight();
    OddQCoord BotLeft();
    OddQCoord BotBot();
    OddQCoord BotRight();

    CubeCoord cube();
};