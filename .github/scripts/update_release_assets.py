import json
import os
import re
from pathlib import Path


# ============================================================
# PLATFORM PREFERENCES
#
# Edit this section to change preferred release packages.
#
# match:
#   Every string must appear in the filename.
#
# extensions:
#   Only these file types are included.
#
# exclude:
#   Files containing any of these strings are excluded.
#
# Matching is case-insensitive.
# ============================================================

PREFERENCES = {
    "Windows": {
        "match": ("windows-x64-vs2026-static",),
        "extensions": (".exe", ".zip"),
        "exclude": (),
    },

    "macOS": {
        "match": ("macos",),
        "extensions": (".dmg", ".tar.gz"),
        "exclude": (),
    },

    "Debian": {
        "match": ("debian-13",),
        "extensions": (".deb","tar.gz"),
        "exclude": (),
    },
    "Ubuntu": {
        "match": ("ubuntu", "26.04"),
        "extensions": (".deb","tar.gz"),
        "exclude": (),
    },

    "openSUSE": {
        "match": ("opensuse", "leap"),
        "extensions": (".rpm","tar.gz"),
        "exclude": (),
    },

    "Fedora": {
        "match": ("fedora","43"),
        "extensions": (".rpm","tar.gz"),
        "exclude": (),
    },

    "Arch Linux": {
        "match": ("-arch-",),
        "extensions": (".tar.gz",),
        "exclude": (),
    },

   "Alpine Linux": {
        "match": ("alpine",),
        "extensions": (".tar.gz",),
        "exclude": (),
    },
}


# ============================================================
# ADDITIONAL RELEASE SECTIONS
# ============================================================

ADDITIONAL = {
    "GLE Library": {
        "match": ("gle-library-",),
        "extensions": (".zip", ".7z", ".tar.xz"),
        "exclude": (),
    },

    "Manual and Documentation": {
        "match_any": ("manual", "documentation", "docs"),
        "extensions": (".pdf", ".zip", ".tar.gz"),
        "exclude": (),
    },
}


# ============================================================
# MATCHING LOGIC
# ============================================================

def matches(filename, config):
    name = filename.lower()

    # Check permitted extensions
    extensions = config.get("extensions", ())

    if extensions and not name.endswith(extensions):
        return False

    # All required characteristics must match
    required = config.get("match", ())

    if not all(term.lower() in name for term in required):
        return False

    # At least one optional characteristic must match
    match_any = config.get("match_any", ())

    if match_any and not any(
        term.lower() in name for term in match_any
    ):
        return False

    # Exclude unwanted configurations
    excluded = config.get("exclude", ())

    if any(term.lower() in name for term in excluded):
        return False

    return True


# ============================================================
# LOAD RELEASE INFORMATION
# ============================================================

with open("release.json", encoding="utf-8") as f:
    release = json.load(f)

body = release.get("body") or ""
assets = release.get("assets") or []


# ============================================================
# COLLECT MATCHING ASSETS
# ============================================================

def collect_assets(config):
    selected = []

    for asset in assets:
        name = asset["name"]
        url = asset["url"]

        if matches(name, config):
            selected.append((name, url))

    return sorted(selected, key=lambda item: item[0].lower())


platform_assets = {
    platform: collect_assets(config)
    for platform, config in PREFERENCES.items()
}

additional_assets = {
    section: collect_assets(config)
    for section, config in ADDITIONAL.items()
}


# ============================================================
# MARKDOWN GENERATION
# ============================================================

def asset_link(name, url):
    # Escape Markdown-sensitive characters in filenames
    label = name.replace("\\", "\\\\")
    label = label.replace("[", "\\[")
    label = label.replace("]", "\\]")

    return f"- [{label}](<{url}>)"


def collapsible_section(title, groups, show_headings=False):
    lines = [
        "<details>",
        f"<summary><strong>{title}</strong></summary>",
        "",
    ]

    count = 0

    for group, packages in groups.items():
        if not packages:
            continue

        count += len(packages)

        if show_headings:
            lines.append(f"### {group}")
            lines.append("")

        for name, url in packages:
            lines.append(asset_link(name, url))

        lines.append("")

    if count == 0:
        lines.append("Packages are being built.")
        lines.append("")

    lines.append("</details>")

    return "\n".join(lines)


# ============================================================
# GENERATE RELEASE SECTIONS
# ============================================================

sections = [
    "<!-- GLE-ASSETS-START -->",

    collapsible_section(
        "Release Assets",
        platform_assets,
        show_headings=True,
    ),
]

for title, packages in additional_assets.items():
    sections.append(
        collapsible_section(
            title,
            {title: packages},
        )
    )

sections.append("<!-- GLE-ASSETS-END -->")

new_section = "\n\n".join(sections)


# ============================================================
# UPDATE EXISTING RELEASE DESCRIPTION
#
# Preserve the changelog and replace only the assets.
# ============================================================

pattern = (
    r"<!-- GLE-ASSETS-START -->.*?"
    r"<!-- GLE-ASSETS-END -->"
)

if re.search(pattern, body, flags=re.DOTALL):
    body = re.sub(
        pattern,
        lambda match: new_section,
        body,
        flags=re.DOTALL,
    )
else:
    body = body.rstrip() + "\n\n" + new_section

Path("release-notes.md").write_text(
    body.rstrip() + "\n",
    encoding="utf-8",
)

print("Updated release asset sections.")

for platform, packages in platform_assets.items():
    print(f"{platform}: {len(packages)} packages")

for section, packages in additional_assets.items():
    print(f"{section}: {len(packages)} packages")