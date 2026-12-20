#pragma once

#include<stdio.h>
#include<math.h>
#include "raylib.h"
#include "rlgl.h"
#include "raymath.h"

#define GRID_W  28
#define GRID_H  28
#define CELL_PX 16
#define CELL_PY 16

#define WIN_WIDTH  (GRID_W * CELL_PX)  
#define WIN_HEIGHT (GRID_H * CELL_PY)

void paint_radius_255(float grid[GRID_H][GRID_W], float cx, float cy, float radius, float peak_0_255); 
