#include<stdio.h>
#include<time.h>
#include<string.h>

#include"maths.h"
#include"nn.h"
#include"dataset.h"
#include"ui.h"

int main(){
    FILE* Fptr;
    Fptr = fopen("./dataset/mnist_train.csv", "r");

    srand(time(NULL));
    randomiseWeights(weights, INPUT_NO, HIDDEN_NO, OUTPUT_NO);

    char line[8192];
    int lineNo = 0;
    float targets[10];

    while(fgets(line, sizeof(line), Fptr)!=NULL){
        lineNo++;
        
        char *end = NULL;
        long parsedLabel = strtol(line, &end, 10);
        if (end == line || *end != ',' || parsedLabel < 0 || parsedLabel >= 10) {
            continue;
        }
        int label = (int)parsedLabel;

        int ok =1;
        for(int i=0; i<784; ++i){
            const char *numStart = end+1;
            long px = strtol(numStart, &end, 10);
            if (end == numStart) {
                ok = 0;
                break;
            }
            if (px < 0) px = 0;
            if (px > 255) px = 255;
            inputs[i] = (float)px / 255.0f;

            if (i < 783 && *end != ',') {
                ok = 0;
                break;
            }
        }
        if (!ok) continue;

        for (int k = 0; k < 10; k++) {
            targets[k] = (k == label) ? 1.0f : 0.0f;
        }

        forwardPass(inputs, hidden, output, weights);
        
        int pred = 0;
        for(int i=1; i<OUTPUT_NO; ++i){
            if (output[i] > output[pred]) {
                pred = i;
            }
        }
        
        const char* color = (pred==label)?ANSI_GREEN:ANSI_RED;
        printf("\n%s--------------------------------", color);
        printf("\nExpected Output: %d", label);
        printf("\nPredicted Output: %d%s", pred, ANSI_RESET);

        backwardPass(inputs, hidden, output, targets, weights, 0.5f);
    }

    fclose(Fptr);
    
    InitWindow(WIN_WIDTH, WIN_HEIGHT, "WritePred");
    SetTargetFPS(60);
    Camera2D camera = { .zoom= 1.0f };
    float grid[GRID_H][GRID_W] = {0};
    int lastPred = -1;

    while (!WindowShouldClose()){

        Vector2 m = GetMousePosition();
        int gx = (int)(m.x / CELL_PX);
        int gy = (int)(m.y / CELL_PY);

        if (gx >= 0 && gx < GRID_W && gy >= 0 && gy < GRID_H) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                if (gx >= 0 && gx < GRID_W && gy >= 0 && gy < GRID_H) {
                    paint_radius_255(grid, (m.x/CELL_PX), (m.y/CELL_PY), 2.0f, 255.0f);
                }
            } else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                grid[gy][gx] = 0.0f;
            }
        }

        if (IsKeyPressed(KEY_C)) {
            memset(grid, 0, sizeof(grid));
        }

        if (IsKeyPressed(KEY_F)) {
            forwardPass((float*)grid, hidden, output, weights);
            int maxIdx = 0;
            for(int i=0; i<OUTPUT_NO; ++i){
                if(output[i]> output[maxIdx])
                    maxIdx = i;
            }
            printf("\nPredicted No: %d", maxIdx);
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);

            BeginMode2D(camera);
            for (int y = 0; y < GRID_H; y++) {
                for (int x = 0; x < GRID_W; x++) {
                    float v = grid[y][x];
                    if (v < 0.0f) v = 0.0f;
                    if (v > 1.0f) v = 1.0f;
                    unsigned char c = (unsigned char)(v * 255.0f);
                    DrawRectangle(x * CELL_PX, y * CELL_PX, CELL_PX, CELL_PX, (Color){c, c, c, 255});
                    DrawRectangleLines(x * CELL_PX, y * CELL_PX, CELL_PX, CELL_PX, LIGHTGRAY);
                }
            }
            EndMode2D();
        EndDrawing();
    }
    CloseWindow();

    return 0;
}


