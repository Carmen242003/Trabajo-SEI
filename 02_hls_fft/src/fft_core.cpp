#include "fft_core.h"
#include "twiddle_lut.h"

static unsigned int bit_reverse(unsigned int x) {
    unsigned int rev = 0;
    for (int i = 0; i < LOG2_N; i++) {
        rev = (rev << 1) | (x & 1);
        x >>= 1;
    }
    return rev;
}

void fft_1d_radix2(data_t re[N], data_t im[N]) {
    // 1. Reordenamiento Bit-Reversal
    for (unsigned int i = 0; i < N; i++) {
        unsigned int j = bit_reverse(i);
        if (i < j) {
            data_t tmp_re = re[i];
            data_t tmp_im = im[i];
            re[i] = re[j];
            im[i] = im[j];
            re[j] = tmp_re;
            im[j] = tmp_im;
        }
    }

    // 2. Etapas de Mariposa Cooley-Tukey Radix-2
    for (int stage = 1; stage <= LOG2_N; stage++) {
        int m = 1 << stage;          // Tamaño del sub-DFT: 2, 4, 8, 16, 32, 64
        int half_m = m >> 1;         // Mitad del sub-DFT: 1, 2, 4, 8, 16, 32
        int twid_step = N >> stage;  // Paso en la tabla twiddle: 32, 16, 8, 4, 2, 1

        for (int k = 0; k < N; k += m) {
            for (int j = 0; j < half_m; j++) {
                int idx_even = k + j;
                int idx_odd  = idx_even + half_m;
                int twid_idx = j * twid_step;

                data_t w_re = TWID_RE[twid_idx];
                data_t w_im = TWID_IM[twid_idx];

                data_t odd_re = re[idx_odd];
                data_t odd_im = im[idx_odd];

                // Multiplicación compleja: t = W * X[odd]
                data_t t_re = w_re * odd_re - w_im * odd_im;
                data_t t_im = w_re * odd_im + w_im * odd_re;

                data_t even_re = re[idx_even];
                data_t even_im = im[idx_even];

                // Actualización de mariposa
                re[idx_even] = even_re + t_re;
                im[idx_even] = even_im + t_im;
                re[idx_odd]  = even_re - t_re;
                im[idx_odd]  = even_im - t_im;
            }
        }
    }
}