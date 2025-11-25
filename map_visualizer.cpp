#include "raylib.h"
#include <vector>
#include <string>
#include <algorithm>

extern int N_runtime;
extern std::string names[11];

// you must declare your adjacency matrix globally:
extern float visualAdj[11][11];


// node positions on screen
static Vector2 coords[11] = {
    {500,100}, {850,180}, {350,200}, {200,420}, {900,350},
    {1100,540}, {600,500}, {300,600}, {700,700}, {500,600}, {1150,400}
};

void showVisualRoute(const std::vector<int>& path) {
    InitWindow(1400, 900, "Delhi Route Visualizer");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        BeginDrawing();
        ClearBackground(BLACK);

        // --- draw all roads ---
        for (int i = 0; i < N_runtime; i++) {
            for (int j = 0; j < N_runtime; j++) {
                if (visualAdj[i][j] < 10000) {
                 DrawLineEx(coords[i], coords[j], 2, GRAY);

// ===== DRAW ROAD WEIGHT LABEL =====
Vector2 mid = {
    (coords[i].x + coords[j].x) / 2,
    (coords[i].y + coords[j].y) / 2
};

char text[16];
sprintf(text, "%.0f", visualAdj[i][j]);   // distance as integer

DrawText(text, mid.x, mid.y, 16, WHITE);


                }
            }
        }

        // --- draw highlighted path ---
        for (int i = 0; i < (int)path.size() - 1; i++) {
            DrawLineEx(coords[path[i]], coords[path[i+1]], 6, YELLOW);
        }

        // --- draw nodes ---
        for (int i = 0; i < N_runtime; i++) {
            Color c = BLUE;

            if (!path.empty()) {
                if (i == path.front()) c = GREEN;
                else if (i == path.back()) c = RED;
                else if (std::find(path.begin(), path.end(), i) != path.end())
                    c = SKYBLUE;
            }

            DrawCircleV(coords[i], 12, c);
            DrawText(names[i].c_str(), coords[i].x + 15, coords[i].y - 10, 14, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();
}
