#pragma once
#include "config.h"


extern float grid1[R][C];
extern float grid2[R][C];
extern float (*old)[C];
extern float (*nw)[C];


void naive(const int time);
void optimized(const int time);
void save_ppm(const char* filename, float grid[][C]);
