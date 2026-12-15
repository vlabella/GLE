
<table border="0" cellspacing="0" cellpadding="0">
  <tr>
    <td width="200" valign="middle">
      <img src="graphics/minimal/gle-icon-dark.svg" alt="GLE Logo" width="200">
    </td>
    <td valign="middle">
      <h1><bold>GLE - Graphics Layout Engine</bold></h1>
      <p>
        <sub>
          <h3>Publication-quality scientific graphics through scripting.</h3>
        </sub>
      </p>
    </td>
  </tr>
</table>



<br clear="all">



An open-source graphics scripting language for producing publication-quality scientific plots, mathematical diagrams, and technical illustrations.

GLE (Graphics Layout Engine) is a powerful, open-source graphics scripting language for creating publication-quality graphs, plots, diagrams, and scientific illustrations. It supports a wide range of visualizations, including function plots, histograms, bar charts, scatter plots, contour plots, color maps, and 3D surface plots. GLE combines an intuitive set of graphics commands with a flexible scripting language featuring variables, subroutines, and control structures, enabling users to create everything from simple plots to complex, highly customized figures. Its integration with LaTeX provides high-quality mathematical typesetting, making it particularly well suited for scientific and technical publications. GLE supports multiple output formats, including PDF, EPS, PS, SVG, PNG, and JPEG.

This repo contains the source code to build the executable for GLE.  The [manual](https://github.com/vlabella/gle-manual) and [library of GLE routines and sample code](https://github.com/vlabella/gle-library) that are distributed with the binary packages are contained in separate repositories here: [gle-manual](https://github.com/vlabella/gle-manual) and [gle-library](https://github.com/vlabella/gle-library).

More information and the binary distributions can be found on the GLE website here http://glx.sourceforge.io or using the link below.

[![Download GLE - Graphics Layout Engine](https://a.fsdn.com/con/app/sf-download-button)](https://sourceforge.net/projects/glx/files/latest/download)

# Building GLE

GLE can be built on Windows, macOS, and Linux using CMake and
platform-specific development tools, such as Visual Studio, Xcode,
and GCC.

## Acquire the GLE Source Code

Clone the GLE repository or download and extract the source code.

For a complete installation, it is also recommended to obtain the
following optional components from GitHub:

- **[GLE Library](https://github.com/vlabella/gle-library):**
  Contains example scripts and include files that extend GLE's
  functionality. Some examples in the user manual depend on these
  include files.

- **[GLE User Manual (PDF)](https://github.com/vlabella/GLE/releases/latest):**
  Available from the latest GLE release and used by QGLE's built-in
  manual viewer.

Neither component is required to build or run GLE. However, both
are recommended for a complete installation and inclusion in
distributable packages.

**Note:** Installation of these optional components is controlled
by the corresponding CMake options, described in the following
sections.


### Building on Linux

Building on Linux requires the gcc compiler and the standard C/C++ libraries.

### 1. **Install the required packages.** 

The following packages provide the complete set of dependencies needed to build GLE with all optional features enabled. This includes LaTeX, which is used by GLE at runtime and is also required if you wish to build the user manual.


#### Debian

```shell
sudo apt-get install -y ca-certificates cmake file git ghostscript gzip zip pandoc 
build-essential dpkg-dev freeglut3-dev 
libboost-dev libbz2-dev libcairo2-dev libdeflate-dev libgs-dev 
libjpeg-dev liblzma-dev libncurses-dev libpixman-1-dev 
libpng-dev libpoppler-cpp-dev libpoppler-dev libtiff-dev 
pkg-config xz-utils zlib1g-dev extra-cmake-modules 
qt6-base-dev dvipng latexmk texlive texlive-latex-extra texlive-science
```

#### Ubuntu

```shell
sudo apt-get install -y 
ca-certificates cmake file git ghostscript gzip zip pandoc build-essential 
dpkg-dev freeglut3-dev libboost-dev libbz2-dev libcairo2-dev libdeflate-dev 
libgs-dev libjpeg-turbo8-dev liblzma-dev libncurses-dev libpixman-1-dev 
libpng-dev libpoppler-cpp-dev libpoppler-dev libtiff-dev 
pkg-config xz-utils zlib1g-dev extra-cmake-modules qt6-base-dev 
dvipng latexmk texlive texlive-latex-extra texlive-science
```

#### Fedora

```shell
sudo dnf install -y  ca-certificates cmake file git ghostscript gzip zip pandoc 
boost-devel bzip2-devel cairo-devel freeglut-devel 
gcc gcc-c++ ghostscript-devel libdeflate-devel 
libjpeg-turbo-devel libpng-devel libtiff-devel make 
ncurses-devel pixman-devel pkgconf-pkg-config 
poppler-cpp-devel poppler-devel rpm-build xz-devel 
zlib-devel extra-cmake-modules qt6-qtbase-devel 
texlive texlive-collection-latexextra 
texlive-collection-mathscience texlive-dvipng latexmk
```

#### Arch Linux

```shell
sudo pacman -Syu --needed 
ca-certificates cmake file git ghostscript gzip zip pandoc 
base-devel boost bzip2 cairo curl freeglut gcc 
libdeflate libjpeg-turbo libpng libtiff ncurses pixman 
pkgconf poppler xz zlib extra-cmake-modules qt6-base 
texlive-basic texlive-bin texlive-latex texlive-latexextra 
texlive-mathscience
```

#### openSUSE (Leap / Tumbleweed)

```shell
sudo zypper install --replacefiles libcurl4
sudo zypper install 
ca-certificates cmake file git ghostscript gzip zip pandoc 
boost-devel cairo-devel freeglut-devel gcc gcc-c++ 
ghostscript-devel libbz2-devel libcurl-devel 
libdeflate-devel libjpeg8-devel libpixman-1-0-devel 
libpng16-devel libpoppler-devel libtiff-devel make 
ncurses-devel pkgconf-pkg-config rpm-build xz-devel 
zlib-devel kf6-extra-cmake-modules qt6-base-devel 
texlive texlive-collection-latexextra 
texlive-collection-mathscience texlive-dvipng texlive-latexmk
```

Note: libcurl4 is needed and will replace libcurl4-mini

#### Alpine Linux

```shell
sudo apk add --no-cache 
ca-certificates cmake file git ghostscript gzip zip pandoc 
build-base boost-dev bzip2-dev cairo-dev curl-dev 
freeglut-dev ghostscript-dev libdeflate-dev 
libjpeg-turbo-dev libpng-dev tiff-dev ncurses-dev 
pixman-dev pkgconf poppler-dev xz-dev zlib-dev 
extra-cmake-modules qt6-qtbase-dev 
texlive texmf-dist-latexextra
```

### 2. Run cmake in the gle directory

This will build the makefiles used for building, installing and packaging GLE.

```shell
cmake -S src -B build -DCMAKE_BUILD_TYPE=Release
```

**Note:** To create the complete GLE package, including examples, GLE include files, and the user manual, the following options must be specified during the initial CMake configuration:

```shell
-DGLE_EXAMPLES_LIBRARY_PATH=/path/to/gle-library
-DGLE_USER_MANUAL_PATH=/path/to/gle-manual.pdf
```

Installation of the PDF user manual is optional and controlled by GLE_USER_MANUAL_PATH. If the PDF is available in the specified directory, it is installed alongside GLE. If not, the installation proceeds normally without the manual. For notes on building the manual see below.

The GLE example library contains include files distributed with GLE that provide important extended functionality beyond the core scripting language. Installing the example library is optional and must be explicitly enabled through the corresponding CMake option. This ensures that the include files are installed in the appropriate location and included in distributable packages. Some scripts in the GLE user manual depend on these include files and may not function correctly if the example library is not installed.

The examples library and user manual can be obtained from their respective GitHub repositories:

- **GLE Examples Library:** [vlabella/gle-library](https://github.com/vlabella/gle-library)
- **GLE User Manual:** [vlabella/gle-manual](https://github.com/vlabella/gle-manual)

### 3. Build GLE

```
cmake --build build
```

### 4. Install GLE in `usr/local/bin`

```
sudo cmake --install build
```

#### Installation directories

Starting with GLE 4.3.9, Linux installation directories follow the [Filesystem Hierarchy Standard (FHS)](https://refspecs.linuxfoundation.org/FHS_3.0/fhs/index.html). By default, files are installed in the following locations:

- **Executables:** `/usr/local/bin`
- **Fonts, configuration files, and includes:** `/usr/local/share/gle-graphics`
- **Documentation:** `/usr/local/share/doc/gle-graphics`

The installation prefix can be changed using `CMAKE_INSTALL_PREFIX` during CMake configuration. For example, to install under `/usr` instead of `/usr/local`:

```shell
cmake -S src -B build -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build
sudo cmake --install build
```

Alternatively, the `DESTDIR` environment variable can be used to stage an installation in a separate directory without changing the configured installation prefix. This is particularly useful when creating distribution packages.

For example:

```shell
DESTDIR=/tmp/gle-package cmake --install build
```

With `CMAKE_INSTALL_PREFIX=/usr`, this installs files under `/tmp/gle-package/usr` rather than directly into `/usr`.

**Note:** `CMAKE_INSTALL_PREFIX` determines the final installation location, while `DESTDIR` prepends a temporary staging directory. They can be used together.

#### Filetype Associations and Desktop Integration

The GLE installation copies the MIME type definition, desktop entry,
and associated icons to their appropriate installation directories.
However, the desktop databases may need to be updated manually before
the file type association is recognized.

Run the following commands, replacing `/usr` with the configured
installation prefix if necessary:

```bash
sudo update-mime-database /usr/share/mime
sudo update-desktop-database /usr/share/applications
sudo gtk-update-icon-cache -f /usr/share/icons/hicolor
```

These commands update the MIME database, desktop application database,
and icon cache, respectively.


### 5. Package (optional)

Use **CPack** to generate a distributable Linux package of GLE.

After successfully building GLE, run:

```bash
cd build
cpack -G <package>
```

Replace `<package>` with the desired Linux package format:

- `RPM` - Red Hat Package Manager (.rpm)
- `DEB` - Debian package (.deb)
- `TGZ` - tar.gz archive

**Note:** The appropriate packaging tools must be installed on the system.


## Building on Windows

Building on windows requires [Visual Studio](https://visualstudio.microsoft.com/), [cmake](https://cmake.org/), and [vcpkg](https://vcpkg.io/) to be installed.  

### 1. Install the ECM package
```
vcpkg install ecm
```

### 2. Install ghostpdl library

Visit [ghostpdl GitHub page](https://github.com/ArtifexSoftware/ghostpdl) and clone the repo or download and unpack the source code.  Only the ghostpdl headers are needed to build GLE.  Building ghostpdl is not required.

### 3. Run cmake in the gle directory

```
cmake -B build -S src
-DCMAKE_TOOLCHAIN_FILE=<VCPKGROOT>/scripts/buildsystems/vcpkg.cmake
    -DVCPKG_TARGET_TRIPLET=x64-windows-release
    -DGHOSTPDL_ROOT=/path/to/ghostpdl
    -DGLE_EXAMPLES_LIBRARY_PATH="/path/to/gle-library"
    -DGLE_USER_MANUAL_PATH="/path/to/gle-manual.pdf"
    -DECM_DIR="<VCPKGROOT>/installed/x64-windows/share/ECM"
```

Replace `<VCPKGROOT>` with the location of vcpkg. This will run vcpkg and download and build the needed libraries.  Be patient it will take some time.

**Note:** The `GLE_USER_MANUAL_PATH` and `GLE_EXAMPLES_LIBRARY_PATH`
CMake options specify the locations of the optional PDF user manual
and GLE examples library, respectively. See the Linux build section
above for additional information on configuring these options and
including these components in the installation and distributable packages.

### 4. **Build**

```
cmake --build build --config Release
```

### 5. **Install GLE**

Install GLE using the following command:

```cmd
cmake --install build --config Release
```

By default, GLE is installed in `C:\Program Files\gle-graphics`.
Add `C:\Program Files\gle-graphics\bin` to your `PATH` environment
variable to run GLE from the command line.

The installation directory can be changed by setting
`CMAKE_INSTALL_PREFIX` during the initial CMake configuration.

Alternatively, the `DESTDIR` environment variable can be used to
stage the installation in a separate directory without changing
the configured installation prefix. For example:

```shell
set "DESTDIR=C:\gle-staging"
cmake --install build --config Release
set "DESTDIR="
```

This is particularly useful when preparing distributable packages.
The installation files are placed under the staging directory,
preserving the configured installation path.

### File Type Associations and Desktop Integration

On Windows, `.gle` files can be associated with QGLE, allowing them
to display the GLE icon in Windows Explorer and open directly in QGLE
when double-clicked.

To create the association, run the installation script located in
`packaging/windows` with the following option:

```cmd
install.cmd --create_filetype_association
```

The script can also be used to remove an existing file type association
using the corresponding removal option.

```cmd
install.cmd --remove_filetype_association
```

### 6. **Package (optional)**

Use **CPack** to generate a distributable Linux package of GLE.

After successfully building GLE, run:

```bash
cd build
cpack -G <package>
```
Replace `<package>` with the desired macOS package format:

- `NSIS` - slef installing executable .exe (requires NSIS installation)
- `ZIP` - Compressed `.zip` archive.
- `7Z` - Compressed `.7z` archive.

**Note:** The appropriate packaging tools must be available on the system.

## Building on macOS

Building on macOS requires [XCode](https://developer.apple.com/xcode/), [cmake](https://cmake.org/), and [Homebrew](https://brew.sh/) to be installed.

### 1. Install the needed packages
```shell
brew install --quiet bash boost cairo ghostscript jpeg-turbo
      libdeflate libpng libtiff pixman zstd poppler extra-cmake-modules 
      pandoc qt texlive
```

### 2. Run cmake in the gle directory

```shell
cmake -S src -B build
    -DGLE_EXAMPLES_LIBRARY_PATH="/path/to/gle-library"
    -DGLE_USER_MANUAL_PATH="path/to/gle-manual.pdf"
```

**Note:** The `GLE_USER_MANUAL_PATH` and `GLE_EXAMPLES_LIBRARY_PATH`
CMake options specify the locations of the optional PDF user manual
and GLE examples library, respectively. See the Linux build section
above for additional information on configuring these options and
including these components in the installation and distributable packages.

### 3. Build 

```shell
cmake --build build --config Release
```

### 4. Install gle in `/usr/local/bin`

```shell
cmake --install build --config Release
```

On macOS, GLE follows the same installation layout as Linux, with files
installed under `/usr/local` by default. You can customize this location
by specifying `CMAKE_INSTALL_PREFIX` during the initial CMake configuration:
```shell
cmake -DCMAKE_INSTALL_PREFIX=/usr ...
```

This installs GLE under `/usr` instead of `/usr/local`.

**Note:** The `qgle.app` application bundle is installed in `<prefix>/bin`
(by default, `/usr/local/bin`). To make QGLE available as a standard macOS
application, manually move `qgle.app` to `/Applications`.  


### 5. Package (optional)

Use **CPack** to generate a distributable Linux package of GLE.

After successfully building GLE, run:

```bash
cd build
cpack -G <package>
```

Replace `<package>` with the desired macOS package format:

- `DragNDrop` - macOS `.dmg` disk image for drag-and-drop installation.
- `TGZ` - Compressed `.tar.gz` archive.

**Note:** The appropriate packaging tools must be available on the system.


## Post Installation Configuration and Testing

#### Install Needed Software

To run GLE these software packages required:

1. LaTeX - A powerful document preparation system widely used for technical and scientific writing. 

	* Windows: visit [MikTeX](https://miktex.org). Download and install the latest version.
	* Linux: `sudo apt install texlive texlive-latex-extra texlive-science dvipng latexmk`.
	* macOS: `brew install texlive`

2. GhostScript - PS/PDF interpreter.
	* Windows: Visit [Ghostscript](https://www.ghostscript.com/). Download and install the latest version.
	* Linux: `sudo apt install ghostscript`.
	* macOS: `brew install ghostscript`

### Finding Dependencies

After installation run:

	gle -finddeps

to have GLE search for it dependency files such as GhostScript and LaTeX.

To test the installation run:

	gle -info

the output should look something like this on Windows:

	GLE version:             4.3.9
	Build date:              Nov 5 2025 14:44:22
	GLE_TOP:                 C:\Program Files\gle-graphics
	GLE_BIN_DIR:             C:\Program Files\gle-graphics\bin
	GLE_USRLIB:              
	GLERC (global):          C:\Program Files\gle-graphics\glerc
	GLERC (user):            C:\Users\<username>\AppData\Roaming\gle-graphics\.glerc
	inittex.ini:             C:\Program Files\gle-graphics\inittex.ini
	GhostScript:             C:\Program Files\gs\gs10.06.0\bin\gswin64c.exe
	GS library:              C:\Program Files\gs\gs10.06.0\bin\gsdll64.dll
	Bitmap import:           JPEG, PNG, TIFF, GIF
	Cairo rendering support: Yes
	Poppler PDF support:     Yes

and this on Linux/macOS:

	GLE version:             4.3.9
	Build date:              Nov 5 2025 19:28:28
	GLE_TOP:                 /usr/local/share/gle-graphics
	GLE_BIN_DIR:             /usr/local/bin
	GLE_USRLIB:
	GLERC (global):          /usr/local/share/gle-graphics/glerc
	GLERC (user):            /home/<username>/.glerc
	inittex.ini:             /usr/local/share/gle-graphics/inittex.ini
	GhostScript:             /usr/bin/gs
	GS library:              /lib/x86_64-linux-gnu/libgs.so
	Bitmap import:           JPEG, PNG, TIFF, GIF
	Cairo rendering support: Yes
	Poppler PDF support:     Yes

#### Optional set GLE_USRLIB and GLE_TOP

GLE will search the path pointed to by environment variable `GLE_USRLIB` for include files.  Set it to a location where you store your include files.  GLE also searches for include files in the current script directory, GLE_BIN_DIR, and GLE_TOP/gleinc by default.  GLE_USRLIB will be searched after these locations.

GLE automatically searches and finds `GLE_TOP` when it starts but setting it as an environment variable can be helpful. 

### Options that control the build

| Option Name | Description | Default Value |
|-------------|-------------|---------------|
| `BUILD_GUI` | Build the QGLE graphical previewer (requires Qt 6). | ON |
| `BUILD_MANIP` | Build the unsupported `manip` program. | OFF |
| `BUILD_TESTING` | Build and enable regression tests using CTest. | OFF |
| `BUILD_MANPAGES` | Build manual pages on Linux. | ON (Linux), OFF (Windows, macOS) |
| `BUILD_DEV_TOOLS` | Build developer diagnostic tools and programs. | OFF |
| `INSTALL_DEV_TOOLS` | Install developer diagnostic tools and programs. | OFF |
| `INSTALL_FBUILD` | Install the `fbuild` program, normally only required during the GLE build process. | OFF |
| `INSTALL_MAKEFMT` | Install the `makefmt` program, normally only required during the GLE build process. | OFF |
| `MSVC_USE_STATIC_RUNTIME` | Use the static MSVC runtime (`/MT`) instead of the dynamic runtime (`/MD`) on Windows. | OFF |
| `GLE_EXAMPLES_LIBRARY_PATH` | Path to the GLE examples library, used when creating distributable packages with CPack. | `./gle-examples` |
| `GLE_USER_MANUAL_PATH` | Path to the GLE manual directory containing `gle-manual.pdf`, used during packaging. | `./gle-manual` |
| `DEVELOPER_INSTALLATION` | On Linux, install all files into the staging area instead of the standard filesystem hierarchy (FHS) locations. | OFF |
| `INSTALL_EXAMPLES` | Install examples from the GLE library, selected by `EXAMPLES_TO_INSTALL`. | OFF |
| `CONSOLE_COLORS` | Enable ANSI color codes in console output. | ON |
| `INSTALL_CREATE_FILETYPE_ASSOCIATION` | Create file associations for `.gle` files during installation. | OFF |
| `WITH_GHOSTSCRIPT_LIBRARY` | Build GLE with Ghostscript library (GhostPDL) support. | ON |
| `USE_POPPLER_GLIB` | Use the Poppler GLib interface instead of the C++ interface. | OFF |
| `BUILD_GHOSTSCRIPT_DETECTION` | Compile and run test code to detect the installed Ghostscript runtime library. | OFF |
| `REGENERATE_CONSTANTS` | Regenerate `gle-constants.h` using Python and SciPy. Not required for normal builds. | OFF |
| `REGENERATE_ICONS` | Regenerate QGLE icons from SVG source files (requires `BUILD_GUI=ON`). | OFF |
| `CMAKE_INSTALL_PREFIX` | Set the installation directory instead of the platform default. | Platform default |


### Regenerating Physical and Mathematical Constants

GLE includes a generated header, `src/gle/gle-constants.h`, containing mathematical and physical constants, including the CODATA physical constants database.

The header is generated by `scripts/constants.py` using Python and SciPy. Mathematical constants use the `mc_` prefix, while physical constants use `pc_`.

The generated header is included in the source distribution, so **regeneration is not required for normal builds**.

### Manual Regeneration

Requirements:

- Python 3
- SciPy

From the repository root:

```bash
python -m pip install scipy
python scripts/constants.py
```

The script generates `gle-constants.h`. Copy the generated file to `src/gle/` if necessary.

### Regeneration During the CMake Build

Enable the following CMake option:

```bash
cmake -S src -B build -DREGENERATE_CONSTANTS=ON
cmake --build build
```

The option defaults to `OFF`:

```cmake
option(REGENERATE_CONSTANTS
    "Regenerate gle-constants.h using Python and SciPy"
    OFF)
```

Regeneration is intended for developers updating the constants database or modifying the generation script. The generated header records the Python, SciPy, and CODATA versions used to produce it.


## Regenerating QGLE Icons

QGLE icons are generated from SVG source files located in the repository's `graphics/` directory.

The SVG files serve as the editable sources for generating platform-specific icons used by QGLE and GLE document associations.

The generation script is:

```text
scripts/generate_icons.py
```

Generated icons are stored in the following locations:

| Platform | Output directory | Format |
|----------|------------------|--------|
| Windows  | `packaging/windows/` | `.ico` |
| macOS    | `packaging/macos/`   | `.icns` |
| Linux    | `packaging/linux/`   | `.png` |

The Qt resource file `graphics/gle-icons.qrc` is also used by QGLE.

### Manual Regeneration

From the repository root:

```bash
python scripts/generate_icons.py
```

### Regeneration During the CMake Build

Enable icon regeneration when configuring GLE:

```bash
cmake -S src -B build \
    -DBUILD_GUI=ON \
    -DREGENERATE_ICONS=ON

cmake --build build
```

Alternatively, invoke the dedicated target:

```bash
cmake --build build --target regenerate_icons
```

The CMake option defaults to `OFF`:

```cmake
option(REGENERATE_ICONS
    "Regenerate QGLE icons from SVG sources (requires BUILD_GUI=ON)"
    OFF)
```

When enabled, icon regeneration is added as a dependency of the `qgle` target, ensuring icons are regenerated before QGLE is built.

As with the constants, generated icons are included in the repository and do not need to be regenerated during normal builds.


## Building the User Manual from Source

If you download the prebuilt PDF user manual, no additional build steps
are necessary. However, if you prefer to build the manual from source,
a working GLE installation is required. This involves two installation
passes:

1. Build and install GLE.
2. Build the PDF manual following the instructions in the
   [GLE Manual repository](https://github.com/vlabella/gle-manual).
3. Run the GLE installation again to install the generated manual.

