#pragma once

#include<stdio.h>
#include<stdlib.h>

#include "nn.h"

#define ANSI_GREEN "\033[32m"
#define ANSI_RED   "\033[31m"
#define ANSI_RESET "\033[0m"

void randomiseWeights(float* weights, int input_no, int hidden_no, int output_no);
int saveWeights(const char* path, const float *weights, int weight_count,
                            const float *hidden_bias, int hidden_count,
                            const float *output_bias, int output_count);
