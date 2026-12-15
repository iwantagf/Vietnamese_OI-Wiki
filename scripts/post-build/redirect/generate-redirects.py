import os
from urllib.parse import urljoin

from mkdocs.config import load_config

site_url = load_config()["site_url"]

f = open("site/_redirects")
nginx = open("site/redirect-nginx.conf", "w")
for cur in f.readlines():
    s, t = cur.strip().split()
    html_path = os.path.join("site", s.strip("/"), "index.html")
    os.makedirs(os.path.dirname(html_path), exist_ok=True)
    with open(html_path, "w") as html_file:
        html_file.write(
            f'<!DOCTYPE html><html><head><link rel="canonical" href="{urljoin(site_url, t)}"/><meta name="robots" content="noindex"><meta charset="utf-8" /><meta http-equiv="refresh" content="0; url={t}" /></head></html>'
        )
