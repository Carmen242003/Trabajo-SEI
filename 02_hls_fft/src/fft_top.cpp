#include "fft_config.h"
#include "fft_core.h"

void fft_2d_top(
    const data_t in_re[N_TOTAL],
    data_t out_re[N_TOTAL],
    data_t out_im[N_TOTAL]
) {
    // Interfaces AXI para integración con Zynq PS en PYNQ-Z2
    #pragma HLS INTERFACE m_axi port=in_re  offset=slave bundle=gmem0 depth=4096
    #pragma HLS INTERFACE m_axi port=out_re offset=slave bundle=gmem1 depth=4096
    #pragma HLS INTERFACE m_axi port=out_im offset=slave bundle=gmem2 depth=4096
    #pragma HLS INTERFACE s_axilite port=return bundle=control

    data_t buf_re[N][N];
    data_t buf_im[N][N];
    data_t trans_re[N][N];
    data_t trans_im[N][N];

    // 1. Carga desde DDR a BRAM local (parte imaginaria de entrada = 0)
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            buf_re[r][c] = in_re[r * N + c];
            buf_im[r][c] = 0.0f;
        }
    }

    // 2. FFT 1D por filas
    for (int r = 0; r < N; r++) {
        fft_1d_radix2(buf_re[r], buf_im[r]);
    }

    // 3. Transposición matricial
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            trans_re[c][r] = buf_re[r][c];
            trans_im[c][r] = buf_im[r][c];
        }
    }

    // 4. FFT 1D por columnas (sobre filas de la matriz transpuesta)
    for (int c = 0; c < N; c++) {
        fft_1d_radix2(trans_re[c], trans_im[c]);
    }

    // 5. Transposición inversa y escritura a DDR
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            out_re[r * N + c] = trans_re[c][r];
            out_im[r * N + c] = trans_im[c][r];
        }
    }
}