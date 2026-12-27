import os
import sys
import numpy as np

N = 64

def make_synthetic_image(n):
    y, x = np.mgrid[0:n, 0:n]
    img = np.zeros((n, n), dtype=np.float32)
    c1, c2 = n // 4, 3 * n // 4
    img[c1:c2, c1:c2] = 0.7
    img += 0.3 * np.sin(2.0 * np.pi * x / 8.0) * np.cos(2.0 * np.pi * y / 16.0)
    img = (img - img.min()) / (img.max() - img.min())
    return img.astype(np.float32)

def load_image(path, n):
    import cv2
    img = cv2.imread(path, cv2.IMREAD_GRAYSCALE)
    if img is None:
        raise FileNotFoundError(f"No se pudo leer la imagen: {path}")
    img = cv2.resize(img, (n, n), interpolation=cv2.INTER_AREA)
    return (img.astype(np.float32) / 255.0)

def write_c_array(f, name, arr):
    flat = arr.reshape(-1)
    f.write(f"static const float {name}[N_TOTAL] = {{\n")
    for i in range(0, flat.size, 8):
        row = ", ".join(f"{float(v):.8f}f" for v in flat[i:i + 8])
        comma = "," if i + 8 < flat.size else ""
        f.write(f"    {row}{comma}\n")
    f.write("};\n\n")

def main():
    base_dir = os.path.dirname(os.path.abspath(__file__))
    datos_dir = os.path.normpath(os.path.join(base_dir, "..", "00_datos"))
    tb_dir = os.path.normpath(os.path.join(base_dir, "..", "02_hls_fft", "tb"))
    os.makedirs(datos_dir, exist_ok=True)
    os.makedirs(tb_dir, exist_ok=True)

    if len(sys.argv) > 1:
        img = load_image(sys.argv[1], N)
        src_desc = sys.argv[1]
    else:
        img = make_synthetic_image(N)
        src_desc = "imagen sintética"

    fft2 = np.fft.fft2(img.astype(np.float64))
    golden_re = fft2.real.astype(np.float32)
    golden_im = fft2.imag.astype(np.float32)

    np.save(os.path.join(datos_dir, "input_img.npy"), img)
    np.save(os.path.join(datos_dir, "golden_re.npy"), golden_re)
    np.save(os.path.join(datos_dir, "golden_im.npy"), golden_im)

    header_path = os.path.join(tb_dir, "test_data.h")
    with open(header_path, "w", encoding="utf-8") as f:
        f.write("#ifndef TEST_DATA_H\n#define TEST_DATA_H\n\n")
        f.write('#include "../src/fft_config.h"\n\n')
        write_c_array(f, "TEST_IN", img)
        write_c_array(f, "GOLDEN_RE", golden_re)
        write_c_array(f, "GOLDEN_IM", golden_im)
        f.write("#endif // TEST_DATA_H\n")

    print(f"Fuente: {src_desc} ({N}x{N})")
    print(f"Guardado .npy en: {datos_dir}")
    print(f"Generado header TB: {header_path}")

if __name__ == "__main__":
    main()