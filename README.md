# PPM image filters in C

![CI](https://github.com/victorcloss/PBN/actions/workflows/ci.yml/badge.svg)

A small command-line image processor written in plain C. It loads a PPM image (P3 format), applies a transformation and saves the result as a new PPM file.

Made with Pedro Wagner for a course assignment at PUCRS.

## Transformations

1. Grayscale
2. Negative
3. X-ray
4. Sepia (old photo look)
5. Rotate 90°
6. Rotate 180°

## Results

| Original | Grayscale | Negative |
|---|---|---|
| ![Original](docs/golden.png) | ![Grayscale](docs/grayscale.png) | ![Negative](docs/negative.png) |
| **X-ray** | **Sepia** | **Rotate 180°** |
| ![X-ray](docs/xray.png) | ![Sepia](docs/sepia.png) | ![Rotate 180](docs/rotated180.png) |

## What is inside

- A `PPMImage` struct with dynamically allocated pixel rows (`malloc`/`free`)
- Parsing and writing of the PPM P3 header and pixel data
- One function per filter, each returning a new image so the original stays untouched

## Run it

```bash
make            # builds ./filters with -Wall -Wextra
cd T1 && ../filters
```

Type the input file name (try `golden.ppm`), pick an option from the menu, and the result is saved next to it, e.g. `sepia_golden.ppm`.

```bash
make test       # runs all 6 filters on the sample image and checks the output files
```

CI builds with `-Werror` and runs `make test` on every push.
