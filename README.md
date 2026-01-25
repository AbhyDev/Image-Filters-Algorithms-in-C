# Image Filters Algorithms in C

A Qt 6 desktop app and a companion CLI that showcase classic image-processing filters written in portable C. Load any bitmap, apply a filter such as blur or Sobel edges, and export the transformed result with either a GUI workflow or a terminal command.

## Table of Contents

- [Highlights](#highlights)
- [Screens & Samples](#screens--samples)
- [Filter Catalog](#filter-catalog)
- [Architecture](#architecture)
- [Getting Started](#getting-started)
  - [Prerequisites](#prerequisites)
  - [Build the Qt GUI](#build-the-qt-gui)
  - [Run the Qt GUI](#run-the-qt-gui)
  - [Build the CLI Reference](#build-the-cli-reference)
  - [Run the CLI Reference](#run-the-cli-reference)
- [Project Layout](#project-layout)
- [Extending the Filters](#extending-the-filters)
- [Troubleshooting](#troubleshooting)
- [License](#license)

## Highlights

- **Two front-ends, shared logic** – both the Qt Widgets GUI and the minimalist command-line utility implement the same filter algorithms via their own `helpers.c` kernels.
- **Pixel-perfect control** – each effect manipulates tightly packed `RGBTRIPLE` buffers with no framework-specific abstractions in the way.
- **Teaching friendly** – clear C implementations of grayscale, sepia, reflection, box blur, and Sobel edge detection.
- **Ready-to-run assets** – sample BMPs (`courtyard.bmp`, `sample1.bmp`) are included for quick experimentation.

## Screens & Samples

Sample bitmaps live at the repo root for manual testing. Capture and add your own before/after screenshots in this section to document results over time.

## Filter Catalog

The GUI filters use the signature `void filter(int height, int width, RGBTRIPLE *image)` (flat buffer), while the CLI filters use `void filter(int height, int width, RGBTRIPLE image[height][width])` (2D VLA). Both operate in-place and clamp every channel to $[0, 255]$ when required.

| Filter | Flag | Description |
| --- | --- | --- |
| Grayscale | `g` | Averages each pixel's RGB channels to produce a luminance-only image.
| Sepia | `s` | Applies the classic sepia-tone matrix with saturation clamping.
| Reflect | `r` | Mirrors the image along its vertical axis by swapping pixels left-to-right.
| Blur | `b` | Uses a 3×3 box blur; copies the original buffer to avoid read/write conflicts.
| Edges | `e` | Runs Sobel edge detection with $G_x$ and $G_y$ kernels and magnitude clamping.

## Architecture

- **Qt GUI** (`DAA_Final/`):
  - Contains its own `helpers.c/.h` and `bmp.h` for filter kernels and pixel representations.
  - Filters use a flat `RGBTRIPLE *` buffer signature for compatibility with Qt's image handling.
  - `MainWindow` manages `QImage` instances for the original and processed frames.
  - On *Apply*, the GUI flattens the image into a contiguous `RGBTRIPLE` array, invokes the selected filter, then hydrates a new `QImage` for display.
  - `CMakeLists.txt` bundles the Qt dependencies and copies the required MinGW DLLs alongside the built executable for easy distribution.
- **CLI reference** (`DAA_Orignal/`):
  - Contains its own `helpers.c/.h` and `bmp.h` with 2D VLA-based filter signatures.
  - Reads/writes 24-bit BMPs directly, applies a single filter selected by a short flag, and preserves BMP padding.

> **Note:** The filter implementations are duplicated across both directories with slightly different signatures. When extending or modifying filters, remember to update both versions to keep them in sync.

## Getting Started

### Prerequisites

- **Windows** with the **Qt 6.9.1 MinGW 64-bit** toolchain installed (adjust paths in `CMakeLists.txt` if your Qt lives elsewhere).
- **CMake** 3.16+
- **Ninja** (or adjust the generator at configure time).
- **Clang** (for the CLI Makefile) or adapt the command to your preferred compiler.

### Build the Qt GUI

Configure once (update the Qt path if needed), then build:

```bash
cmake -S DAA_Final -B DAA_Final/build -G Ninja -DCMAKE_PREFIX_PATH="C:/Qt/6.9.1/mingw_64"
cmake --build DAA_Final/build
```

The post-build steps copy `qt6core.dll`, `qt6gui.dll`, `qt6widgets.dll`, `libgcc_s_seh-1.dll`, and the `platforms/qwindows.dll` plugin into the output directory. Add any missing DLLs if the app complains at runtime.

### Run the Qt GUI

After a successful build, launch the app from the build tree:

```bash
DAA_Final/build/Desktop_Qt_6_9_1_MinGW_64_bit-Debug/ImageProcessor.exe
```

Workflow:

1. **Load** an image (BMP, PNG, or JPEG) via *Load*.
2. **Pick** a filter from the dropdown.
3. **Apply** to preview the processed result.
4. **Save** to export the transformed image.

### Build the CLI Reference

From `DAA_Orignal/`, compile with the provided Makefile (clang command shown; substitute another compiler if preferred):

```bash
cd DAA_Orignal
make
```

This produces `filter.exe` alongside the sources.

### Run the CLI Reference

Invoke the tool with one of the filter flags and provide input/output BMP paths:

```bash
./filter -g courtyard.bmp grayscale.bmp
```

Flags map one-to-one to the GUI filters: `-g` (grayscale), `-s` (sepia), `-r` (reflect), `-b` (blur), `-e` (edges).

## Project Layout

```
Image-Filters-Algorithms-in-C/
├── DAA_Final/              # Qt 6 GUI front-end, CMake project
│   ├── bmp.h               # BMP header structures and RGBTRIPLE definition
│   ├── helpers.c           # Filter kernels (flat buffer signature)
│   ├── helpers.h           # Filter function declarations
│   ├── main.cpp            # QApplication entry point
│   ├── mainwindow.cpp      # Qt Widgets UI logic
│   ├── mainwindow.h        # MainWindow class declaration
│   ├── mainwindow.ui       # Qt Designer UI layout
│   ├── CMakeLists.txt      # CMake build configuration
│   └── CMakeLists.txt.user # Qt Creator user settings (local)
├── DAA_Orignal/            # CLI reference implementation
│   ├── bmp.h               # BMP header structures (identical to GUI version)
│   ├── helpers.c           # Filter kernels (2D VLA signature)
│   ├── helpers.h           # Filter function declarations
│   ├── filter.c            # BMP reader/writer + filter dispatcher
│   └── Makefile            # Build script for CLI
├── courtyard.bmp           # Sample input image
├── sample1.bmp             # Additional sample
├── .gitignore              # Git ignore rules
├── LICENSE                 # Apache License 2.0
└── README.md               # This file
```

## Extending the Filters

1. Add your new kernel to **both** `DAA_Final/helpers.c` (flat buffer) and `DAA_Orignal/helpers.c` (2D VLA) and declare it in the respective `helpers.h` files.
2. **GUI:** append the filter name and short flag to `MainWindow`'s combo box (constructor) and extend the `switch` in `on_btnApply_clicked().`
3. **CLI:** update `filters` in `DAA_Orignal/filter.c`, add a matching `case`, and rebuild.
4. If the filter needs access to the original pixels while writing results (e.g., convolution), follow the `blur`/`edges` pattern: allocate a temporary copy, guard `malloc`, and `free` it before returning.

## Troubleshooting

- **Missing DLLs:** confirm the `QT_DEPENDENT_DLL_NAMES` list in `CMakeLists.txt` matches your Qt/MinGW installation. Copy any extra DLLs the runtime reports as missing.
- **Unsupported BMP:** the CLI expects uncompressed 24-bit BMP 4.0 files. Convert other formats before running through the terminal tool.
- **Memory errors:** both blur and edges allocate copies of the image. Low-memory environments should detect the failure and skip filtering gracefully.
- **Build directory noise:** keep the `DAA_Final/build/` directory out of version control; regenerate freely when switching Qt versions or compilers.

## License

Released under the [Apache License 2.0](./LICENSE). When contributing, include the Apache header in new source files and keep attribution notices intact.