#!/usr/bin/env bash

set -eo pipefail

DIRNAME="$(dirname -- "${BASH_SOURCE[0]}")"

THEME_NAME="mkdocs-material"

# Clear undesired caches under netlify
if [[ "$PREBUILD_NETLIFY" == "1" ]]; then
  rm -rf -- "$THEME_NAME"
fi

if ! git submodule update --init --recursive 2>/dev/null || [[ ! -d "$THEME_NAME/.git" && ! -f "$THEME_NAME/.git" ]]; then
  rm -rf -- "$THEME_NAME"
  git clone --depth=1 https://github.com/OI-wiki/mkdocs-material.git "$THEME_NAME"
fi
git -C "$THEME_NAME" log -1

"$DIRNAME"/install-theme-vendor.sh
