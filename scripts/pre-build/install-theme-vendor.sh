#!/usr/bin/env bash

set -euo pipefail

VENDOR_DIR="mkdocs-material/material/templates/assets/vendor"
# Match the renderer and NewCM font versions in yarn.lock.
MATHJAX_URL=${MATHJAX_URL:-"https://registry.npmjs.org/mathjax/-/mathjax-4.1.0.tgz"}
MATHJAX_FONT_URL=${MATHJAX_FONT_URL:-"https://registry.npmjs.org/@mathjax/mathjax-newcm-font/-/mathjax-newcm-font-4.1.0.tgz"}

mkdir -p "$VENDOR_DIR"
TEMP_DIR="$(mktemp -d "$VENDOR_DIR/.mathjax.XXXXXXXX")"
trap 'rm -rf -- "$TEMP_DIR"' EXIT

download_package() {
    local url="$1"
    local directory="$2"
    mkdir -p "$directory"
    curl --fail --silent --show-error --location --retry 2 "$url" |
        tar -xzf - -C "$directory" --strip-components=1
}

download_package "$MATHJAX_URL" "$TEMP_DIR/mathjax"
download_package "$MATHJAX_FONT_URL" "$TEMP_DIR/mathjax/mathjax-newcm-font"

test -s "$TEMP_DIR/mathjax/tex-mml-svg.js"
test -s "$TEMP_DIR/mathjax/mathjax-newcm-font/svg/dynamic/latin.js"

rm -rf -- "$VENDOR_DIR/mathjax"
mv -- "$TEMP_DIR/mathjax" "$VENDOR_DIR/mathjax"
