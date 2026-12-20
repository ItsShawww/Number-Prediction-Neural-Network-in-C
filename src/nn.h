#pragma once

#include<stdio.h>
#include<math.h>

#define INPUT_NO 784
#define HIDDEN_NO 128
#define OUTPUT_NO 10

extern float hiddenBIAS[HIDDEN_NO];
extern float outputBIAS[OUTPUT_NO];

extern float inputs[INPUT_NO];
extern float hidden[HIDDEN_NO];
extern float output[OUTPUT_NO];
extern float weights[(INPUT_NO*HIDDEN_NO)+(HIDDEN_NO+OUTPUT_NO)];

float sigmoid(float x);
float sigmoidDerivative(float x);
int forwardPass(float* inputs, float* hidden, float* output, float* weights);
int backwardPass(float* inputs, float* hidden, float* output,float* targets, float* weights, float lr);
