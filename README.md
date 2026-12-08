# PPM image filters in C

A small command-line image processor written in plain C. It loads a PPM image (P3 format), applies a transformation and saves the result as a new PPM file.

Made with Pedro Wagner for a course assignment at PUCRS.

## Transformations

1. Grayscale
2. Negative
3. X-ray
4. Sepia (old photo look)
5. Rotate 90°
6. Rotate 180°

## What is inside

- A `PPMImage` struct with dynamically allocated pixel rows (`malloc`/`free`)
- Parsing and writing of the PPM P3 header and pixel data
- One function per filter, each returning a new image so the original stays untouched

## Run it

```bash
gcc -o filters T1/T1.c
./filters
```

Type the input file name (try `T1/golden.ppm`), pick an option from the menu, and the processed image is saved to a new file.
