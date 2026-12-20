#include "dataset.h"

static void init_uniform_range(float* weights, int count, float limit) {
    for (int i = 0; i < count; ++i) {
        float u = (float)rand() / (float)RAND_MAX;
        weights[i] = (u * 2.0f - 1.0f) * limit;    
    }
}

void randomiseWeights(float* weights, int input_no, int hidden_no, int output_no) {
    int ih_count = input_no * hidden_no;
    int ho_count = hidden_no * output_no;

    float ih_limit = sqrtf(6.0f / (float)(input_no + hidden_no));
    float ho_limit = sqrtf(6.0f / (float)(hidden_no + output_no));

    init_uniform_range(weights, ih_count, ih_limit);
    init_uniform_range(weights + ih_count, ho_count, ho_limit);
}

int saveWeights(const char* path, const float *weights, int weight_count,
                 const float *hidden_bias, int hidden_count,
                 const float *output_bias, int output_count){
     FILE *fp = fopen(path, "w");
     if (!fp) {
        perror("fopen");
        return -1;
     }

     fprintf(fp, "weights %d\n", weight_count);
     for (int i = 0; i < weight_count; ++i) {
        fprintf(fp, "%.9g\n", weights[i]);
     }

     fprintf(fp, "hidden_bias %d\n", hidden_count);
     for (int i = 0; i < hidden_count; ++i) {
        fprintf(fp, "%.9g\n", hidden_bias[i]);
     }

     fprintf(fp, "output_bias %d\n", output_count);
     for (int i = 0; i < output_count; ++i) {
        fprintf(fp, "%.9g\n", output_bias[i]);
     }

     if (fclose(fp) != 0) {
        perror("fclose");
        return -1;
     }
     return 0;
}
