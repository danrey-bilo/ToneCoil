"""Verify local manual links and compare the collection index with the source packages."""

from functools import lru_cache
from html.parser import HTMLParser
import json
from pathlib import Path
import re
from urllib.parse import unquote, urlsplit


ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / "docs"
COLLECTIONS = ROOT / "collections"


class Links(HTMLParser):
    def __init__(self):
        super().__init__()
        self.targets = []
        self.anchors = set()

    def handle_starttag(self, tag, attrs):
        for key, value in attrs:
            if key in ("href", "src") and value:
                self.targets.append(value)
            if key == "id" and value:
                self.anchors.add(value)


@lru_cache(maxsize=None)
def scan(path):
    body = path.read_text("utf-8")
    page = Links()
    if path.suffix == ".md":
        body = re.sub(r"^```.*?^```\s*$", "", body, flags=re.MULTILINE | re.DOTALL)
        for label in re.findall(r"^#+ (.+)$", body, re.MULTILINE):
            anchor = re.sub(r"[^\w -]", "", label.lower()).strip().replace(" ", "-")
            page.anchors.add(anchor)
        body = re.sub(r"`[^`\n]*`", "", body)
        page.targets.extend(re.findall(r"\[[^\]\n]*\]\(([^)\s]+)", body))
    page.feed(body)
    return page


def local_links():
    pages = [ROOT / "README.md", ROOT / "THIRD_PARTY.md", ROOT / "frontend/README.md",
             DOCS / "index.html", *DOCS.rglob("*.md"),
             *COLLECTIONS.glob("*/README.md"), *COLLECTIONS.glob("*/dsp/README.md")]
    issues = []
    count = 0
    for path in pages:
        for link in scan(path).targets:
            url = urlsplit(link)
            if url.scheme or url.netloc:
                continue
            count += 1
            target = (path.parent / unquote(url.path)).resolve() if url.path else path
            if not target.is_relative_to(ROOT) or not target.exists():
                issues.append(f"{path.relative_to(ROOT)} -> {link} (missing target)")
            elif url.fragment and unquote(url.fragment) not in scan(target).anchors:
                issues.append(f"{path.relative_to(ROOT)} -> {link} (missing section)")
    if issues:
        raise ValueError("\n".join(issues))
    print(f"Checked {count} local references across {len(pages)} documents")


def library_index():
    table = (DOCS / "collections.md").read_text("utf-8")
    rows = re.findall(r"^\| \[.+?\]\(\.\./collections/([^/]+)/(?:dsp/)?README\.md\)"
                      r" \| (\d+) \| (\d+) \| (.+?) \|$", table, re.MULTILINE)
    indexed = {slug for slug, *_ in rows}
    folders = {path.name for path in COLLECTIONS.iterdir() if path.is_dir()}
    if not folders or folders != indexed or len(rows) != len(folders):
        raise ValueError("Update the collection links in docs/collections.md")
    for folder, devices, patches, sample in rows:
        base = COLLECTIONS / folder
        modules = json.loads((base / "modules/index.json").read_text("utf-8")) if (base / "modules").exists() else []
        presets = json.loads((base / "presets/index.json").read_text("utf-8"))
        if (len(modules), len(presets)) != (int(devices), int(patches)):
            raise ValueError(f"Incorrect catalog totals for {folder}")
        if sample not in {preset["name"] for preset in presets}:
            raise ValueError(f"Unknown preset for {folder}: {sample}")
    devices = sum(int(row[1]) for row in rows)
    presets = sum(int(row[2]) for row in rows)
    if f"| **Total** | **{devices}** | **{presets}** |" not in table:
        raise ValueError("Update the total row in docs/collections.md")
    print(f"Matched {len(rows)} collections, {devices} modules and {presets} presets")


if __name__ == "__main__":
    local_links()
    library_index()
