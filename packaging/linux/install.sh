#!/bin/bash
#
# -- install.sh  - GLE installation script for Linux/macOS
#
# usage
#  to install gle and create filetype association
#   sudo install.sh --prefix=/usr/local
#  to install gle and DO NOT create filetype association
#   sudo install.sh --prefix=/usr/local --no_create_filetype_association
# after installation these can be run
#  to create filetype association
#   sudo install.sh --create_filetype_association
#  to uninstall
#   sudo install.sh --uninstall
#  to uninstall and remove user config files
#   sudo install.sh --uninstall --remove_config

DEFAULT_INSTALL_PREFIX="/usr/local"
echo -e "GLE installation script"
USER_HOME=$(eval echo "~$SUDO_USER")
INSTALL=true
CREATE_ASSOCIATION=true
INSTALL_PREFIX=
UNINSTALL=false
REMOVE_CONFIG=false


# Parse command-line options
while [[ $# -gt 0 ]]; do
    case "$1" in
        --prefix)
            shift
            if [[ "$1" == "/usr" || "$1" == "/usr/local" ]]; then
                INSTALL_PREFIX="$1"
            else
                echo "Invalid prefix. Use /usr or /usr/local."
                exit 1
            fi
            ;;
        --uninstall)
            UNINSTALL=true
            INSTALL=false
            CREATE_ASSOCIATION=false
            ;;
        --create_filetype_association)
            CREATE_ASSOCIATION=true
            INSTALL=false
            ;;
        --no_create_filetype_association)
            CREATE_ASSOCIATION=false
            ;;
        --remove_config)
            REMOVE_CONFIG=true
            INSTALL=false
            ;;
        *)
            echo "Usage: $0 [--prefix /usr|/usr/local] [--uninstall] [--create_filetype_association] [--remove_config]"
            exit 1
            ;;
    esac
    shift
done

if [[ "$INSTALL" == "true" || "$UNINSTALL" == "true" ]]; then
    # Check for root privileges first
    if [[ $EUID -ne 0 ]]; then
        echo "Error: Please run this script as root (e.g., using sudo)."
        exit 1
    fi
fi

if [[ "$INSTALL" == "false" ]]; then
    # not installing - determine if is installed and exit if it is not
    FILE_NAME="gle"
    DIRS=("/usr/local/bin" "/usr/bin")
    INSTALL_PREFIX=""
    for dir in "${DIRS[@]}"; do
        if [[ -f "$dir/$FILE_NAME" ]]; then
            INSTALL_PREFIX="${dir%/bin}"
            break
        fi
    done
    if [[ -z "$INSTALL_PREFIX" ]]; then
        echo "GLE not found in ${DIRS[*]}.  GLE does not appear to be installed.  Exiting."
        exit 1
    fi
fi

if $UNINSTALL; then
    echo "Uninstalling GLE from $INSTALL_PREFIX..."
    rm "$INSTALL_PREFIX/bin/gle" "$INSTALL_PREFIX/bin/qgle" "$INSTALL_PREFIX/bin/manip"
    rm -rf "$INSTALL_PREFIX/share/gle-graphics"
    rm -rf "$INSTALL_PREFIX/share/doc/gle-graphics"
    rm -f "$INSTALL_PREFIX/share/man/man1/gle.1.gz"
    rm -f "$INSTALL_PREFIX/share/man/man1/qgle.1.gz"
    rm -f "$INSTALL_PREFIX/share/man/man1/manip.1.gz"
    rm -f "$INSTALL_PREFIX/share/man/man1/glebtool.1.gz"
    # -- Remove desktop integration
    MIME_DIR="$INSTALL_PREFIX/share/mime"
    DESKTOP_DIR="$INSTALL_PREFIX/share/applications"
    ICON_DIR="$INSTALL_PREFIX/share/icons/hicolor/256x256"

    rm -f "$MIME_DIR/packages/gle-graphics.xml"
    rm -f "$DESKTOP_DIR/qgle.desktop"

    rm -f "$ICON_DIR/apps/qgle.png"
    rm -f "$ICON_DIR/mimetypes/application-x-gle.png"

    # -- Refresh desktop databases
    if command -v update-mime-database >/dev/null 2>&1; then
        update-mime-database "$MIME_DIR"
    fi

    if command -v update-desktop-database >/dev/null 2>&1; then
        update-desktop-database "$DESKTOP_DIR"
    fi

    if command -v gtk-update-icon-cache >/dev/null 2>&1; then
        gtk-update-icon-cache -f \
            "$INSTALL_PREFIX/share/icons/hicolor" || true
    fi
    if $REMOVE_CONFIG; then
        echo "Removing GLE config files"
        rm "$USER_HOME/.config/gle"
        rm "$USER_HOME/.glerc"
    fi
    echo "GLE has been removed."
    exit 0
fi

if $INSTALL; then
    # Prompt user for installation directory if no option provided
    # If no prefix provided, prompt user with default /usr/local
    if [[ -z "$INSTALL_PREFIX" ]]; then
        read -p "Choose installation directory [$DEFAULT_INSTALL_PREFIX by default]: " USER_INPUT
        if [[ -z "$USER_INPUT" ]]; then
            INSTALL_PREFIX=$DEFAULT_INSTALL_PREFIX
        elif [[ "$USER_INPUT" == "/usr" || "$USER_INPUT" == "/usr/local" ]]; then
            INSTALL_PREFIX="$USER_INPUT"
        else
            echo "Invalid choice. Please run the script again and choose /usr or /usr/local."
            exit 1
        fi
    fi
    echo "Installing GLE to $INSTALL_PREFIX..."

    # Create directories
    mkdir -p "$INSTALL_PREFIX/bin"
    mkdir -p "$INSTALL_PREFIX/share/doc/gle-graphics"
    mkdir -p "$INSTALL_PREFIX/share/gle-graphics"

    # Copy files
    cp -v bin/gle "$INSTALL_PREFIX/bin/"
    cp -v bin/qgle "$INSTALL_PREFIX/bin/"
    cp -v bin/manip "$INSTALL_PREFIX/bin/"
    cp glerc "$INSTALL_PREFIX/share/gle-graphics"
    cp init.tex "$INSTALL_PREFIX/share/gle-graphics"
    cp inittex.ini "$INSTALL_PREFIX/share/gle-graphics"
    cp -v doc/* "$INSTALL_PREFIX/share/doc/gle-graphics/"
    cp -r gleinc "$INSTALL_PREFIX/share/gle-graphics/gleinc"
    cp -r font "$INSTALL_PREFIX/share/gle-graphics/font"
    cp -r man1 "$INSTALL_PREFIX/share/man"
    # set environment variable
    export GLE_TOP=$INSTALL_PREFIX/share/gle-graphics
    # run finddeps
    sudo -u "$SUDO_USER" gle -finddeps
    # show user information
    sudo -u "$SUDO_USER" gle -info
fi

#
# -- Install desktop integration
#
if $CREATE_ASSOCIATION; then
    echo "Installing GLE desktop integration..."

    MIME_DIR="$INSTALL_PREFIX/share/mime"
    DESKTOP_DIR="$INSTALL_PREFIX/share/applications"
    ICON_DIR="$INSTALL_PREFIX/share/icons/hicolor/256x256"

    # -- MIME type registration
    install -Dm644 \
        integration/gle-graphics.xml \
        "$MIME_DIR/packages/gle-graphics.xml"

    # -- Desktop application registration
    install -Dm644 \
        integration/qgle.desktop \
        "$DESKTOP_DIR/qgle.desktop"

    # -- QGLE application icon
    install -Dm644 \
        integration/qgle.png \
        "$ICON_DIR/apps/qgle.png"

    # -- GLE document icon
    install -Dm644 \
        integration/gle-document.png \
        "$ICON_DIR/mimetypes/application-x-gle.png"

    # -- Update desktop databases
    if command -v update-mime-database >/dev/null 2>&1; then
        update-mime-database "$MIME_DIR"
    fi

    if command -v update-desktop-database >/dev/null 2>&1; then
        update-desktop-database "$DESKTOP_DIR"
    fi

    if command -v gtk-update-icon-cache >/dev/null 2>&1; then
        gtk-update-icon-cache -f \
            "$INSTALL_PREFIX/share/icons/hicolor" || true
    fi

    echo "GLE desktop integration installed."
fi
echo "GLE Installation complete."