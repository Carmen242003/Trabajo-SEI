#include <iostream>
#include <cmath>
#include "../src/fft_config.h"
#include "test_data.h"

int main() {
    static data_t in_re[N_TOTAL];
    static data_t out_re[N_TOTAL];
    static data_t out_im[N_TOTAL];

    for (int i = 0; i < N_TOTAL; i++) {
        in_re[i] = static_cast<data_t>(TEST_IN[i]);
    }

    // Llamada al acelerador bajo prueba (DUT)
    fft_2d_top(in_re, out_re, out_im);

    // Validación frente al Golden Model de NumPy
    double max_err = 0.0;
    double sum_sq_err = 0.0;

    for (int i = 0; i < N_TOTAL; i++) {
        double hw_re = static_cast<double>(out_re[i]);
        double hw_im = static_cast<double>(out_im[i]);
        double ref_re = static_cast<double>(GOLDEN_RE[i]);
        double ref_im = static_cast<double>(GOLDEN_IM[i]);

        double err_re = std::abs(hw_re - ref_re);
        double err_im = std::abs(hw_im - ref_im);
        double err = std::sqrt(err_re * err_re + err_im * err_im);

        if (err > max_err) {
            max_err = err;
        }
        sum_sq_err += (err_re * err_re + err_im * err_im);
    }

    double rmse = std::sqrt(sum_sq_err / N_TOTAL);

    std::cout << "========================================" << std::endl;
    std::cout << "Validacion FFT 2D (" << N << "x" << N << ")" << std::endl;
    std::cout << "Error Maximo Absoluto : " << max_err << std::endl;
    std::cout << "RMSE                  : " << rmse << std::endl;
    std::cout << "========================================" << std::endl;

    if (rmse < 0.5) {
        std::cout << "TEST SUPERADO (PASS)" << std::endl;
        return 0;
    } else {
        std::cout << "TEST FALLIDO (FAIL)" << std::endl;
        return 1;
    }
}