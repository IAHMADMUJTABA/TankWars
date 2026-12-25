#include "terrain.h"
#include <cmath>
#include <cstdlib>
#include <queue>

void generate_terrain(Room& room) {

    room.terrain.clear();

    for (int y = 0; y < GRID_HEIGHT; y++) {

        std::vector<uint8_t> row(GRID_WIDTH, 0);

        room.terrain.push_back(row);
    }

    std::srand(room.terrain_seed);

    int shift = std::rand() % 10;

    for (int x = 0; x < GRID_WIDTH; x++) {

        int height = 115 + (int)(20 * std::sin(x * 0.03 + shift));

        for (int y = height; y < GRID_HEIGHT; y++) {

            room.terrain[y][x] = 1;
        }
    }
}

void make_crater(Room& room, int hit_x, int hit_y, int radius) {

    for (int y = 0; y < GRID_HEIGHT; y++) {

        for (int x = 0; x < GRID_WIDTH; x++) {

            int dx = x - hit_x;
            int dy = y - hit_y;

            if (dx * dx + dy * dy <= radius * radius) {

                room.terrain[y][x] = 0;
            }
        }
    }
}

int collapse_floating_land(Room& room) {

    int safe[GRID_HEIGHT][GRID_WIDTH] = {0};

    std::queue<int> row_q;

    std::queue<int> col_q;


    int bottom = GRID_HEIGHT - 1;

    for (int x = 0; x < GRID_WIDTH; x++) {

        if (room.terrain[bottom][x] == 1) {

            safe[bottom][x] = 1;

            row_q.push(bottom);

            col_q.push(x);
        }
    }

    while (!row_q.empty()) {

        int r = row_q.front();
        int c = col_q.front();

        row_q.pop();
        col_q.pop();

        if (r - 1 >= 0 && room.terrain[r - 1][c] == 1 && safe[r - 1][c] == 0) {

            safe[r - 1][c] = 1;

            row_q.push(r - 1);

            col_q.push(c);
        }

        if (r + 1 < GRID_HEIGHT && room.terrain[r + 1][c] == 1 && safe[r + 1][c] == 0) {

            safe[r + 1][c] = 1;

            row_q.push(r + 1);

            col_q.push(c);
        }

        if (c - 1 >= 0 && room.terrain[r][c - 1] == 1 && safe[r][c - 1] == 0) {

            safe[r][c - 1] = 1;

            row_q.push(r);

            col_q.push(c - 1);
        }
        if (c + 1 < GRID_WIDTH && room.terrain[r][c + 1] == 1 && safe[r][c + 1] == 0) {

            safe[r][c + 1] = 1;
            row_q.push(r);
            col_q.push(c + 1);
        }
    }

    int fallen = 0;

    for (int x = 0; x < GRID_WIDTH; x++) {

        for (int y = GRID_HEIGHT - 2; y >= 0; y--) {

            if (room.terrain[y][x] == 1 && safe[y][x] == 0) {

                room.terrain[y][x] = 0;

                int drop_y = y;

                while (drop_y + 1 < GRID_HEIGHT && room.terrain[drop_y + 1][x] == 0) {

                    drop_y++;
                }

                room.terrain[drop_y][x] = 1;

                fallen++;
            }
        }
    }

    return fallen;
}
