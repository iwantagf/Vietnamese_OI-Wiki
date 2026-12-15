# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is an **unofficial Vietnamese translation** of [OI Wiki](https://github.com/OI-wiki/OI-wiki), a competitive programming (OI / ICPC) knowledge wiki built with MkDocs. Content in `docs/` has been translated from Chinese; build tooling, CI workflows and most script output messages are still inherited from upstream and remain in Chinese.

**Read `translate_rules.md` before editing any content.** It is the binding style guide for this fork and covers:
- Translate fully, never summarize or drop paragraphs or examples.
- Keep all Markdown/MkDocs syntax intact: frontmatter, heading levels, indentation, `--8<-- "docs/..."` snippet includes, admonitions/tabs (`???+ note "..."`, `=== "C++"`). Only the quoted titles get translated. When renaming a published heading, keep its old anchor with `{ #old-id }`.
- Never change LaTeX inside `$...$` / `$$...$$`, except Chinese text inside `\text{}` / `\mathrm{}`.
- A fixed terminology table: which terms become Vietnamese (e.g. 动态规划 → Quy hoạch động) and which stay in English (Segment Tree, Fenwick Tree, Treap, Dijkstra, ...).
- In code files under `docs/**/code/`, translate **only comments**. Never touch identifiers, logic or formatting.

## Commands

```bash
uv sync                                  # Python deps (MkDocs + plugins)
yarn install                             # Node deps (remark, checker, post-build, MathJax SSR)
./scripts/pre-build/install-theme.sh     # Fetch mkdocs-material theme + vendor MathJax (required before serve/build)

uv run mkdocs serve -v                   # Dev server at http://127.0.0.1:8000
uv run mkdocs build -v                   # Static build into site/

# Markdown checks (custom checker; -a all files, -f <path> one path, -i ignore warnings, -r suggestions)
node --loader ts-node/esm scripts/checker/checker.ts -f docs/basic/binary.md
yarn docs:format:check                   # = checker.ts -i
yarn docs:format:remark                  # Reformat docs/ in place with remark (.remarkrc.js)

python3 scripts/check-characters.py      # Invisible/odd Unicode characters
yarn scripts:format:check                # Prettier on scripts/**/*.ts
uv run python -m unittest test.test_linter_patch  # Unit tests for scripts/linter_patch.py
```

**Example-code tests:** `scripts/correctness_check.py` compiles each C++ example with `g++ -std=c++17` and diffs its output against test data. The list of files comes from `$FILES_TO_TEST`, which `scripts/get_files_to_test.py` produces from the git diff. Test data lives in `docs/<section>/examples/<topic>/*.in` / `*.ans`, next to `docs/<section>/code/<topic>/`. To skip a file, create `<name>.skip_test`.

## Architecture

- **Content**: `docs/<section>/*.md`. Code examples live in `docs/<section>/code/<topic>/` and are pulled into pages with `pymdownx.snippets` (`--8<-- "docs/..."`). `check_paths: true` makes a wrong path break the build.
- **Navigation**: the `nav:` section of `mkdocs.yml`, with Vietnamese titles. A new page must be added there.
- **Theme**: `mkdocs-material/` is a git submodule (OI-wiki's fork of Material). The install scripts clone it when the submodule fails. `install-theme-vendor.sh` downloads MathJax 4.1.0 and the NewCM font into `mkdocs-material/material/templates/assets/vendor/mathjax/`. Their versions must match `yarn.lock`.
- **MkDocs hook** (`hooks/on_env.py`): fails the build early when the vendored MathJax assets are missing. It also adds a `nav_math` Jinja filter that renders `\(...\)` math in nav titles.
- **Math rendering uses MathJax SVG output in both modes.** Glyphs are drawn as paths, so math stays readable when a browser blocks web fonts (CHTML output broke in that case). Don't switch back to CHTML.
  - Client-side (`mkdocs serve`, previews): `docs/_static/js/math-csr.js` configures MathJax and re-typesets on every instant-navigation page change (`document$`).
  - Server-side (production): after `mkdocs build`, `scripts/post-build/html-postprocess.ts math external-links` pre-renders math into the HTML. Each page gets one hidden `<svg id="MJX-SVG-global-cache">` with the glyphs it uses, placed inside `article.md-content__inner` so instant navigation swaps it with the page. `task-handler.ts` overrides the NewCM SVG font's `dynamicPrefix`, because MathJax 4.1.0 points it at the browser bundle.
- **Deployment**: Vercel (`vercel.json` → `scripts/vercel/build.sh`). That script installs deps, clones the theme directly (no submodule on Vercel), injects the git hash and `site_url` into `mkdocs.yml` with sed, builds, then runs the post-processing step. Output goes to `site/`. The `.github/workflows/` (gh-pages, Baidu push, Gitee mirror) and `scripts/netlify/` setups come from upstream and are not this fork's production path.
- **Patches**: `patches/` is applied to node_modules by `patch-package` on `yarn install`.
