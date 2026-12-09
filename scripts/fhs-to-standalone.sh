#!/usr/bin/env bash
# -- fhs-to-standalone.sh
#    Convert a staged FHS GLE installation into a standalone directory
#    for distributable tar or ZIP archives.
#
#    SOURCE/bin/                      -> DEST/bin/
#    SOURCE/share/gle-graphics/       -> DEST/
#    SOURCE/share/doc/gle-graphics/   -> DEST/doc/
#    SOURCE/share/man/                -> DEST/man/
#
#    Converts the FHS layout:
#
#      SOURCE/
#        bin/
#        share/gle-graphics/
#        share/doc/gle-graphics/
#        share/man/
#
#    Into the standalone layout:
#
#      DEST/
#        bin/
#        font/
#        gleinc/
#        doc/
#        man/
#        glerc
#        init.tex
#        inittex.ini
#
#    Usage: fhs-to-standalone.sh SOURCE DEST [FORMATS] [REMOVE] [--force]
#    SOURCE   FHS installation prefix, e.g. destroot/usr or destroot/usr/local
#    DEST     Standalone distribution directory, e.g. packages/gle-4.4.0
#    FORMATS  none (default), gz, bz2, xz, zip; comma-separated combinations
#    REMOVE   true or false (default). Remove DEST only if all archives succeed.
#
# The FHS source is never modified.
# Existing output is preserved unless --force is specified.
#
set -euo pipefail

usage() {
    echo "Usage: $0 SOURCE DEST [FORMATS] [REMOVE] [--force]" >&2
    exit 2
}

[[ $# -ge 2 && $# -le 5 ]] || usage

SOURCE=$1
DEST=$2
FORMATS=${3:-none}
REMOVE=${4:-false}
FORCE=false

if [[ $# -eq 5 ]]; then
    if [[ "$5" == "--force" ]]; then
        FORCE=true
    else
        usage
    fi
fi


case "$REMOVE" in true|false) ;; *) echo "REMOVE must be true or false" >&2; usage ;; esac

IFS=',' read -r -a FORMAT_LIST <<< "$FORMATS"
[[ ${#FORMAT_LIST[@]} -gt 0 ]] || usage

# Validate the entire request before touching any output.
declare -A seen=()
ARCHIVE_SUFFIXES=()
for format in "${FORMAT_LIST[@]}"; do
    case "$format" in
        none) suffix='' ;;
        gz)   suffix='.tar.gz' ;;
        bz2)  suffix='.tar.bz2' ;;
        xz)   suffix='.tar.xz' ;;
        zip)  suffix='.zip' ;;
        *) echo "Unsupported compression format: $format" >&2; usage ;;
    esac
    [[ ! -v seen[$format] ]] || { echo "Duplicate format: $format" >&2; exit 2; }
    seen[$format]=1
    ARCHIVE_SUFFIXES+=("$suffix")
done

if [[ ${#FORMAT_LIST[@]} -gt 1 && -v seen[none] ]]; then
    echo "'none' cannot be combined with compressed formats" >&2
    exit 2
fi
if [[ "$REMOVE" == true && -v seen[none] ]]; then
    echo "Cannot remove standalone tree without compression" >&2
    exit 2
fi

[[ -d "$SOURCE/bin" && -d "$SOURCE/share/gle-graphics" ]] || {
    echo "Expected SOURCE/bin and SOURCE/share/gle-graphics: $SOURCE" >&2
    exit 1
}
SOURCE=$(cd "$SOURCE" && pwd -P)
DEST_PARENT=$(dirname "$DEST")
DEST_NAME=$(basename "$DEST")
[[ -n "$DEST_NAME" && "$DEST_NAME" != '.' && "$DEST_NAME" != '..' ]] || usage
mkdir -p "$DEST_PARENT"
DEST_PARENT=$(cd "$DEST_PARENT" && pwd -P)
DEST="$DEST_PARENT/$DEST_NAME"

case "$DEST/" in
    "$SOURCE/"*)
        echo "Destination cannot be inside source" >&2
        exit 1
        ;;
esac

case "$SOURCE/" in
    "$DEST/"*)
        echo "Source cannot be inside destination" >&2
        exit 1
        ;;
esac

if [[ -e "$DEST" || -L "$DEST" ]]; then
    if $FORCE; then
        echo "Removing existing destination: $DEST"
        rm -rf -- "$DEST"
    else
        echo "Destination exists: $DEST" >&2
        exit 1
    fi
fi

ARCHIVES=()
for suffix in "${ARCHIVE_SUFFIXES[@]}"; do
    [[ -n "$suffix" ]] || continue
    archive="$DEST$suffix"
    if [[ -e "$archive" || -L "$archive" ]]; then
        if ! $FORCE; then
            echo "Archive exists: $archive" >&2
            exit 1
        fi
    fi
    ARCHIVES+=("$archive")
done
if [[ -v seen[zip] ]]; then
    command -v zip >/dev/null 2>&1 || { echo "zip utility is required" >&2; exit 1; }
fi

TEMP=$(mktemp -d "$DEST_PARENT/.${DEST_NAME}.tmp.XXXXXXXX")
cleanup() {
    if [[ -n "${TEMP:-}" && -d "$TEMP" ]]; then rm -rf -- "$TEMP"; fi
}
trap cleanup EXIT

cp -a "$SOURCE/bin" "$TEMP/bin"
cp -a "$SOURCE/share/gle-graphics/." "$TEMP/"
if [[ -d "$SOURCE/share/doc/gle-graphics" ]]; then
    mkdir -p "$TEMP/doc"
    cp -a "$SOURCE/share/doc/gle-graphics/." "$TEMP/doc/"
fi
if [[ -d "$SOURCE/share/man" ]]; then
    mkdir -p "$TEMP/man"
    cp -a "$SOURCE/share/man/." "$TEMP/man/"
fi

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

# -- Include platform-specific integration and installation script
case "$(uname -s)" in
    Linux)
        PACKAGING_DIR="$REPO_ROOT/packaging/linux"

        # Desktop integration files
        mkdir -p "$TEMP/integration"
        cp -a "$SOURCE/share/mime/packages/gle-graphics.xml" "$TEMP/integration/"
        cp -a "$SOURCE/share/applications/qgle.desktop" "$TEMP/integration/"

        # Application and document icons
        cp -a "$PACKAGING_DIR/qgle.png" "$TEMP/integration/"
        cp -a "$PACKAGING_DIR/gle-document.png" "$TEMP/integration/"
        ;;

    Darwin)
        PACKAGING_DIR="$REPO_ROOT/packaging/macos"
        # qgle.app already contains Info.plist and icons
        ;;

    *)
        echo "Error: Unsupported platform: $(uname -s)" >&2
        exit 1
        ;;
esac

# -- Include platform-specific standalone installation script
INSTALL_SCRIPT="$PACKAGING_DIR/install.sh"

if [[ ! -f "$INSTALL_SCRIPT" ]]; then
    echo "Error: Installation script not found: $INSTALL_SCRIPT" >&2
    exit 1
fi

install -m 755 "$INSTALL_SCRIPT" "$TEMP/install.sh"

mv -- "$TEMP" "$DEST"
TEMP=''
echo "Created standalone directory: $DEST"

# Generate each requested format from the same standalone tree.
# With set -e, a failed archive prevents directory removal.
for format in "${FORMAT_LIST[@]}"; do

    case "$format" in
        none)
            continue
            ;;
        gz)
            archive="$DEST.tar.gz"
            ;;
        bz2)
            archive="$DEST.tar.bz2"
            ;;
        xz)
            archive="$DEST.tar.xz"
            ;;
        zip)
            archive="$DEST.zip"
            ;;
    esac

    temp_archive=$(mktemp "$DEST_PARENT/.archive.XXXXXXXX")

    case "$format" in
        gz)
            tar -czf "$temp_archive" \
                -C "$DEST_PARENT" "$DEST_NAME"
            ;;
        bz2)
            tar -cjf "$temp_archive" \
                -C "$DEST_PARENT" "$DEST_NAME"
            ;;
        xz)
            tar -cJf "$temp_archive" \
                -C "$DEST_PARENT" "$DEST_NAME"
            ;;
        zip)
            rm -f "$temp_archive"
            temp_archive="${temp_archive}.zip"

            (
                cd "$DEST_PARENT"
                zip -qry "$temp_archive" "$DEST_NAME"
            )
            ;;
    esac

    if [[ ! -s "$temp_archive" ]]; then
        echo "Archive creation failed: $archive" >&2
        exit 1
    fi

    mv -f -- "$temp_archive" "$archive"

    echo "Created archive: $archive"
done

if [[ "$REMOVE" == true ]]; then
    rm -rf -- "$DEST"
    echo "Removed standalone directory: $DEST"
fi
