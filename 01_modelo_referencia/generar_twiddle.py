import os
import math

N = 64

def clean_zero(val):
    return 0.0 if abs(val) < 1e-12 else val

def main():
    base_dir = os.path.dirname(os.path.abspath(__file__))
    out_path = os.path.normpath(
        os.path.join(base_dir, "..", "02_hls_fft", "src", "twiddle_lut.h")
    )
    os.makedirs(os.path.dirname(out_path), exist_ok=True)

    tw_re = [clean_zero(math.cos(-2.0 * math.pi * k / N)) for k in range(N // 2)]
    tw_im = [clean_zero(math.sin(-2.0 * math.pi * k / N)) for k in range(N // 2)]

    with open(out_path, "w", encoding="utf-8") as f:
        f.write("#ifndef TWIDDLE_LUT_H\n#define TWIDDLE_LUT_H\n\n")
        f.write('#include "fft_config.h"\n\n')
        f.write("static const data_t TWID_RE[N / 2] = {\n")
        for i in range(0, len(tw_re), 4):
            row = ", ".join(f"{v:.9f}f" for v in tw_re[i:i + 4])
            comma = "," if i + 4 < len(tw_re) else ""
            f.write(f"    {row}{comma}\n")
        f.write("};\n\n")

        f.write("static const data_t TWID_IM[N / 2] = {\n")
        for i in range(0, len(tw_im), 4):
            row = ", ".join(f"{v:.9f}f" for v in tw_im[i:i + 4])
            comma = "," if i + 4 < len(tw_im) else ""
            f.write(f"    {row}{comma}\n")
        f.write("};\n\n#endif // TWIDDLE_LUT_H\n")

    print(f"Generado: {out_path} (N={N}, {N // 2} factores twiddle)")

if __name__ == "__main__":
    main()