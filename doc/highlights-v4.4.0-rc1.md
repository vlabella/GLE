## V4.4.0 Release Highlights 

- **Cross-Platform Support:** Improved compatibility with Windows, Linux, and macOS, including Intel and ARM architectures.
- **Dataset Functions:** Added `smooth()`, `normalize()`, `clip()`, `slice()`, `derivative()`, `integrate()`, and `integral()` for dataset manipulation and analysis.
- **MATERIALIZE Command:** Enables immediate evaluation of `LET` data series for use with dataset functions, `ndata()`, and `datavalue()`.
- **Color Functions:** Added `HSV()`, `HSL()`, `CMYK()`, and `color_intensity()`.
- **Scientific Color Scales:** Added `colorscale()` with 20 predefined scales, including Viridis, Plasma, Inferno, and Cividis.
- **Physical Constants:** Added access to the complete SciPy CODATA database, including values, units, and uncertainties, without requiring SciPy.
- **Mathematical Functions:** Added gamma, Bessel, interpolation, numerical comparison, and other mathematical functions.
- **Rendering Improvements:** Enhanced Cairo font support, Ghostscript detection, and automatic rendering engine fallback.
- **Build and Platform Integration:** Improved CMake builds, macOS file associations, Linux manpages, self-signed Windows executables and installers, and release artifact attestations.
- **Library and Stability Improvements:** Updated Feynman diagram support, added graph markers and utilities, modernized C++ code, and fixed bugs.