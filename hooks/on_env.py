import re
from pathlib import Path

from mkdocs.exceptions import ConfigurationError


def on_config(config):
    mathjax = Path(config.theme.dirs[0]) / "assets/vendor/mathjax"
    required_assets = (
        "tex-mml-svg.js",
        "mathjax-newcm-font/svg/dynamic/latin.js",
    )
    missing = [name for name in required_assets if not (mathjax / name).is_file()]
    if missing:
        raise ConfigurationError(
            f"Missing MathJax assets: {', '.join(missing)}. "
            "Run ./scripts/pre-build/install-theme.sh before building or serving the wiki."
        )
    return config

def _nav_math():
    raw_re = r"\\\((.+?)\\\)"
    target = r'<span class="arithmatex">\(\1\)</span>'
    r = re.compile(raw_re)
    def nav_math(s):
        return r.sub(target, s).replace(" <span", "&nbsp;<span").replace("</span> ", "</span>&nbsp;")
    return nav_math

def on_env(env, config, files, **kwargs):
    env.filters["nav_math"] = _nav_math()
    return env
