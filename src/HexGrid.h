#pragma once

#include <iostream>
#include <iomanip>
#include <array>
#include <vector>
#include <algorithm>

#include "Coordinates.h"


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

    std::array<T, HEIGHT>& operator[](int idx) { return m_grid[idx]; }
    const std::array<T, HEIGHT>& operator[](int idx) const { return m_grid[idx]; }

    int width() const { return WIDTH; }
    int height() const { return HEIGHT; }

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

    void map(void (*mapFunc)(T& val, int x, int y)) {
        for(int x = 0; x < WIDTH; x++)
            for(int y = 0; y < HEIGHT; y++)
                mapFunc(m_grid[x][y], x, y);
    }

    std::vector<const T*> neighborhood(CubeCoord center, int size) const {
        std::vector<const T*> results;
        results.reserve(3 * size * (size + 1) + 1);

        for (int deltaQ = -size; deltaQ <= size; deltaQ++) {
            int rMin = std::max(-size, -deltaQ - size);
            int rMax = std::min(size, -deltaQ + size);

            for (int deltaR = rMin; deltaR <= rMax; deltaR++) {
                int deltaS = -deltaQ - deltaR;

                CubeCoord targetCube = {
                    center.q + deltaQ,
                    center.r + deltaR,
                    center.s + deltaS
                };
                OddQCoord target = targetCube.oddQ();

                if(target.x >= 0 && target.x < WIDTH && target.y >= 0 && target.y < HEIGHT)
                    results.push_back(&m_grid[target.x][target.y]);
            }
        }

        return results;
    }

    friend std::ostream& operator<<(std::ostream& os, const HexGrid& grid) {
        for (int x = 0; x < WIDTH; x += 2)
            os << ((x == 0) ? " ___" : "     ___");
        os << '\n';

        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                if (x % 2 == 0) {
                    os << "/" << grid.m_grid[x][y] << "\\";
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
                    os << grid.m_grid[x][y];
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