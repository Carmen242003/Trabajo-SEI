# Acelerador Hardware de FFT 2D en PYNQ-Z2 (Vitis HLS + Vivado)

Implementación y análisis de optimización de un acelerador hardware de **FFT Bidimensional** sobre la placa **PYNQ-Z2** (`xc7z020clg400-1`), desarrollado con **AMD Vitis HLS 2024.2** y **Vivado 2024.2**.

## Estructura del Repositorio

* **`00_datos/`**: Imágenes de validación y ficheros de referencia generados para los bancos de pruebas (*testbenches*).
* **`01_modelo_referencia/`**: Modelo matemático de referencia (*Golden Model*) en Python/NumPy y generador de tablas *twiddle*.
* **`02_hls_fft/`**: Código fuente C++ sintetizable (`fft_core.cpp`, `fft_top.cpp`), cabeceras y *testbench* de verificación para Vitis HLS.
* **`03_vivado_hw/`**: Proyecto de integración hardware (*Block Design* con Zynq PS, IP FFT 2D y AXI GPIO dual) y restricciones físicas (`.xdc`).
* **`04_pynq_sw/`**: *Notebooks* de Jupyter para validación offline frente a NumPy y demostración en tiempo real con webcam USB mediante `Overlay`.
* **`05_memoria_latex/`**: Documentación técnica y memoria del proyecto en LaTeX.
