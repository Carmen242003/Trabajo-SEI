#ifndef FFT_CONFIG_H
#define FFT_CONFIG_H

#include <ap_int.h>
#include <ap_fixed.h>

#define N 64
#define LOG2_N 6
#define N_TOTAL (N * N)

// Iteración 1 (Baseline): Coma flotante de 32 bits
typedef float data_t;

// Prototipo de la función Top-Level para síntesis HLS
void fft_2d_top(
    const data_t in_re[N_TOTAL],
    data_t out_re[N_TOTAL],
    data_t out_im[N_TOTAL]
);

#endif // FFT_CONFIG_H