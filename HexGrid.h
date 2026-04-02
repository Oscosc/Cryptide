#pragma once

#include <iostream>
#include <iomanip>
#include <array>

// Using odd-q system (impaires shiftée vers le bas)

struct OddQCoord;

struct CubeCoord {
    int q, r, s;

    CubeCoord() {}
    CubeCoord(int q, int r, int s) : q(q), r(r), s(s) {}

    CubeCoord TopLeft()  { return CubeCoord(q-1, r,   s+1); }
    CubeCoord TopTop()   { return CubeCoord(q,   r-1, s+1); }
    CubeCoord TopRight() { return CubeCoord(q+1, r-1, s  ); }
    CubeCoord BotLeft()  { return CubeCoord(q-1, r+1, s  ); }
    CubeCoord BotBot()   { return CubeCoord(q,   r+1, s-1); }
    CubeCoord BotRight() { return CubeCoord(q+1, r,   s-1); }

    OddQCoord oddQ();
};

struct OddQCoord {
    int x, y;

    OddQCoord() {}
    OddQCoord(int x, int y) : x(x), y(y) {}

    OddQCoord TopLeft()  { return cube().TopLeft().oddQ(); }
    OddQCoord TopTop()   { return cube().TopTop().oddQ(); }
    OddQCoord TopRight() { return cube().TopRight().oddQ(); }
    OddQCoord BotLeft()  { return cube().BotLeft().oddQ(); }
    OddQCoord BotBot()   { return cube().BotBot().oddQ(); }
    OddQCoord BotRight() { return cube().BotRight().oddQ(); }

    CubeCoord cube() {
        int parity = x & 1;
        int r = y - (x - parity) / 2;
        return CubeCoord(x, r, -x-r);
    }
};

inline OddQCoord CubeCoord::oddQ() {
    return {q, r + (q - (q & 1)) / 2};
}


CubeCoord coord(const OddQCoord& hex) {
    int parity = hex.x & 1;
    int q = hex.x;
    int r = hex.y - (hex.x - parity) / 2;
    return CubeCoord(q, r, -q-r);
}


template<typename T, int WIDTH, int HEIGHT>
class HexGrid
{
public:

    HexGrid() {}

    HexGrid(const T (&grid)[WIDTH][HEIGHT]) {
        for (int x = 0; x < WIDTH; ++x) {
            for (int y = 0; y < HEIGHT; ++y) {
                m_grid[x][y] = grid[x][y];
            }
        }
    }

    HexGrid(const T defaultValue) {
        for(int x = 0; x < width(); x++)
            for(int y = 0; y < height(); y++)
                m_grid[x][y] = defaultValue;
    }

    HexGrid(T (*map)(int x, int y, int width, int height)) {
        for(int x = 0; x < width(); x++)
            for(int y = 0; y < height(); y++)
                m_grid[x][y] = map(x, y, WIDTH, HEIGHT);
    }

    T& operator[](int idx) { return m_grid[idx]; }
    const T& operator[](int idx) const { return m_grid[idx]; }

    const int width() const { return WIDTH; }
    const int height() const { return HEIGHT; }

    template<int B_WIDTH>
    auto concatHorizontaly(const HexGrid<T, B_WIDTH, HEIGHT>& other) const 
    {
        HexGrid<T, WIDTH + B_WIDTH, HEIGHT> result;

        for (int x = 0; x < WIDTH; ++x) {
            for (int y = 0; y < HEIGHT; ++y) {
                result.m_grid[x][y] = this->m_grid[x][y];
            }
        }

        for (int x = 0; x < B_WIDTH; ++x) {
            for (int y = 0; y < HEIGHT; ++y) {
                result.m_grid[x + WIDTH][y] = other.m_grid[x][y];
            }
        }

        return result;
    }

    template<int B_HEIGHT>
    auto concatVerticaly(const HexGrid<T, WIDTH, B_HEIGHT>& other) const 
    {
        HexGrid<T, WIDTH, HEIGHT + B_HEIGHT> result;

        for (int x = 0; x < WIDTH; ++x) {
            for (int y = 0; y < HEIGHT; ++y) {
                result.m_grid[x][y] = this->m_grid[x][y];
            }

            for (int y = 0; y < B_HEIGHT; ++y) {
                result.m_grid[x][HEIGHT + y] = other.m_grid[x][y];
            }
        }

        return result;
    }

    auto rotate() const {
        HexGrid<T, HEIGHT, WIDTH> result;

        for(int x = 0; x < WIDTH; x++)
            for(int y = 0; y < HEIGHT; y++)
                result.m_grid[HEIGHT - y - 1][x] = this->m_grid[x][y];
        
        return result;
    }

    auto invert() const {
        HexGrid<T, WIDTH, HEIGHT> result;

        for(int x = 0; x < WIDTH; x++)
            for(int y = 0; y < HEIGHT; y++)
                result.m_grid[WIDTH - x - 1][HEIGHT - y - 1] = this->m_grid[x][y];
        
        return result;
    }

    friend std::ostream& operator<<(std::ostream& os, const HexGrid& grid) {
        for (int x = 0; x < WIDTH; x += 2)
            os << ((x == 0) ? " ___" : "     ___");
        os << '\n';

        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                if (x % 2 == 0) {
                    os << "/" << std::setw(3) << grid.m_grid[x][y] << "\\";
                } else {
                    if (y == 0) {
                        os << "___";
                    } else {
                        os << "___";
                        if (x == WIDTH - 1) os << "/";
                    }
                }
            }
            os << '\n';

            for (int x = 0; x < WIDTH; ++x) {
                if (x % 2 == 0) {
                    os << "\\___/";
                } else {
                    os << std::setw(3) << grid.m_grid[x][y];
                    if (x == WIDTH - 1) os << "\\";
                }
            }
            os << '\n';
        }

        if (WIDTH > 1) {
            for (int x = 0; x < WIDTH; ++x) {
                if (x % 2 == 0) os << ((x == 0) ? "    " : "   ");
                else os << "\\___/";
            }
            os << '\n';
        }
        
        return os << '\n';
    }

    template<typename U, int W, int H> friend class HexGrid;

private:

    std::array<std::array<T, HEIGHT>, WIDTH> m_grid;
};