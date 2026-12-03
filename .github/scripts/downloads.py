#!/usr/bin/env python3
"""Updates .github/badges/downloads.json (the README "Downloads" badge).

total = downloads of the GitHub release files + downloads reported by the Brewology page.

The Brewology page may refuse requests from automated clients. In that case the last known
Brewology number is kept; it is stored in .github/badges/brewology-downloads.txt and can be edited
by hand.
"""
import json
import os
import re
import urllib.request

BREW_URL = "https://store.brewology.com/ahomebrew.php?brewid=1007737"
BREW_FILE = ".github/badges/brewology-downloads.txt"
OUT_FILE = ".github/badges/downloads.json"
UA = ("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) "
      "Chrome/124.0 Safari/537.36")


def http_get(url, headers=None):
    req = urllib.request.Request(url, headers=headers or {})
    with urllib.request.urlopen(req, timeout=30) as r:
        return r.read().decode("utf-8", "replace")


def github_downloads(repo, token):
    total, page = 0, 1
    while True:
        h = {"Accept": "application/vnd.github+json", "User-Agent": "ps3mio-badge"}
        if token:
            h["Authorization"] = "Bearer " + token
        data = json.loads(http_get("https://api.github.com/repos/%s/releases?per_page=100&page=%d" % (repo, page), h))
        for rel in data:
            for a in rel.get("assets", []):
                total += int(a.get("download_count", 0))
        if len(data) < 100:
            return total
        page += 1


def parse_brewology(html):
    """The first number written next to the word "Downloads" (before or after it)."""
    text = re.sub(r"<script.*?</script>|<style.*?</style>", " ", html, flags=re.S | re.I)
    text = re.sub(r"<[^>]+>", " ", text)
    text = re.sub(r"&nbsp;|\s+", " ", text)
    for pat in (r"downloads?\s*[:\-]?\s*([0-9][0-9,\.]*)", r"([0-9][0-9,\.]*)\s*downloads?"):
        m = re.search(pat, text, re.I)
        if m:
            digits = re.sub(r"[^0-9]", "", m.group(1))
            if digits:
                return int(digits)
    return None


def human(n):
    if n >= 1000000:
        s = "%.1fM" % (n / 1000000.0)
    elif n >= 1000:
        s = "%.1fk" % (n / 1000.0)
    else:
        return str(n)
    return s.replace(".0", "")


def main():
    repo = os.environ.get("GITHUB_REPOSITORY", "akram-vzx/ps3mio")
    gh = github_downloads(repo, os.environ.get("GITHUB_TOKEN", ""))

    brew = None
    try:
        brew = parse_brewology(http_get(BREW_URL, {"User-Agent": UA, "Accept": "text/html"}))
        print("Brewology page: %s" % brew)
    except Exception as e:  # blocked, offline, changed ...
        print("Brewology page could not be read: %s" % e)

    if brew is None:
        try:
            brew = int(open(BREW_FILE).read().strip() or 0)
        except (OSError, ValueError):
            brew = 0
        print("using the stored Brewology number: %d" % brew)
    else:
        with open(BREW_FILE, "w") as f:
            f.write("%d\n" % brew)

    total = gh + brew
    print("GitHub %d + Brewology %d = %d" % (gh, brew, total))
    with open(OUT_FILE, "w") as f:
        json.dump({"schemaVersion": 1, "label": "Downloads", "message": human(total),
                   "color": "44bb00", "cacheSeconds": 300}, f)
        f.write("\n")


if __name__ == "__main__":
    main()
