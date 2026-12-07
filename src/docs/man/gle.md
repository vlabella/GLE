% GLE(1)
% GLE Graphics Layout Engine @GLE_VERSION@


# NAME

gle - Graphics Layout Engine

# SYNOPSIS

`gle` [options] *file.gle* ...

# DESCRIPTION

GLE (Graphics Layout Engine) is a graphics scripting language designed for creating publication-quality graphs, plots, diagrams, figures, and slides. GLE supports function plots, histograms, bar graphs, scatter plots, contour lines, color maps, surface plots, and more. Its scripting language supports subroutines, variables, and flow control. GLE uses LaTeX for text output and supports mathematical formulas. Output formats include EPS, PS, PDF, JPEG, and PNG.

# DOCUMENTATION

The full GLE manual is available in PDF format from the GLE website: <https://glx.sourceforge.io/>.

# OPTIONS

`-help`
: Show command-line help.

`-info`
: Output version, build date, GLE_TOP, GLE_BIN, and related information.

`-verbosity`
: Set console output verbosity.

`-device`
: Select output device(s).

`-cairo`
: Use the Cairo output device.

`-resolution`
: Set bitmap and PDF output resolution.

`-fullpage`
: Select full-page output.

`-landscape`
: Select landscape full-page output.

`-output`
: Specify output filename.

`-nosave`
: Do not write an output file (dry run).

`-preview`
: Preview output with QGLE.

`-gs`
: Preview output with Ghostscript.

`-version`
: Select a GLE version to run.

`-compatibility`
: Select compatibility mode.

`-calc`
: Run in calculator mode.

`-catcsv`
: Pretty-print a CSV file to standard output.

`-tex`
: Indicate that the script includes LaTeX expressions.

`-inc`
: Create an `.inc` file with LaTeX code.

`-texincprefix`
: Add the given subdirectory to the path in the `.inc` file.

`-mkinittex`
: Create `inittex.ini` from `init.tex`.

`-nocolor`
: Force grayscale output.

`-transparent`
: Create transparent output (with PNG device).

`-noctrl-d`
: Exclude CTRL-D from PostScript output.

`-nomaxpath`
: Disable the upper bound on drawing-path complexity.

`-noligatures`
: Disable ligatures for `fl` and `fi`.

`-gsoptions`
: Specify additional Ghostscript options.

`-safemode`
: Disable filesystem reading and writing.

`-allowread`
: Allow reading from a given path.

`-allowwrite`
: Allow writing to a given path.

`-keep`
: Preserve temporary files.

# FILES

`@GLE_INSTALL_DATA@/glerc`
: System-wide configuration file.

`~/.glerc`
: Per-user configuration file.

# ENVIRONMENT

`GLE_USRLIB`
: Search path for include files.

`GLE_TOP`
: Location of fonts and other resources.

# LICENSE

Copyright (C) 2009 GLE. The original manual-page source carries the Modified BSD License. See the GLE source distribution for the complete license and disclaimer.
