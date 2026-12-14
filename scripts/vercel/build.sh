#!/usr/bin/env bash

set -eo pipefail

# Install uv if not available
if ! command -v uv &> /dev/null; then
    pip install uv
fi

# Install Python and Node dependencies
uv sync --index-url "${PYPI_MIRROR:-https://pypi.org/simple/}"
yarn --frozen-lockfile --production

# Install theme submodule and vendor assets
PREBUILD_NETLIFY=1 scripts/pre-build/install-theme.sh

# Inject git hash into mkdocs.yml
git rev-parse --short HEAD | xargs -I % sed -i "s/githash: ''/githash: '%'/g" mkdocs.yml || true

# Dynamically set site_url for Vercel preview/production URLs
DEPLOY_HOST="${VERCEL_PROJECT_PRODUCTION_URL:-${VERCEL_URL:-}}"
if [[ -n "$DEPLOY_HOST" ]]; then
    export SITE_URL="https://${DEPLOY_HOST}"
    sed -i "s|^site_url:.*|site_url: '${SITE_URL}'|" mkdocs.yml
fi

# Build static site with MkDocs
uv run mkdocs build -v

# Post-build: server-side MathJax rendering and external link attributes
export NODE_OPTIONS="--max_old_space_size=3072"
node --loader ts-node/esm scripts/post-build/html-postprocess.ts math external-links
