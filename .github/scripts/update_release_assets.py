import json
import os
import re
from pathlib import Path
from datetime import datetime, timezone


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

# ============================================================
# RELEASE HIGHLIGHTS
#
# Displayed at the top of the GitHub release description.
# ============================================================

# ============================================================
# GLE DESCRIPTION AND TAGLINE
# ============================================================

GLE_TAGLINE = "GLE: Publication-quality scientific graphics through scripting."

GLE_DESCRIPTION = """
GLE provides a powerful scripting environment for creating
publication-quality scientific graphs and illustrations.
""".strip()


# ============================================================
# RELEASE HIGHLIGHTS
#
# Read from docs/highlights-<tag>.txt
# ============================================================

tag = os.environ.get("RELEASE_TAG")

if not tag:
    raise RuntimeError("RELEASE_TAG environment variable is not set")

highlights_file = Path("docs") / f"highlights-{tag}.md"

if highlights_file.is_file():
    RELEASE_HIGHLIGHTS = highlights_file.read_text(
        encoding="utf-8"
    ).strip()
else:
    print(f"No release highlights found: {highlights_file}")
    RELEASE_HIGHLIGHTS = ""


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
# RELEASE VERSION AND DATE
# ============================================================

version = release.get("tagName") or tag

published_at = release.get("publishedAt")

if published_at:
    release_date = datetime.fromisoformat(
        published_at.replace("Z", "+00:00")
    ).strftime("%B %d, %Y")
else:
    release_date = datetime.now(
        timezone.utc
    ).strftime("%B %d, %Y")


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
# GENERATE RELEASE INTRODUCTION
# ============================================================

introduction = [
    f"## GLE {version}",
    f"**Release Date:** {release_date}",
    GLE_TAG_LINE,
]

if RELEASE_HIGHLIGHTS:
    introduction.append(RELEASE_HIGHLIGHTS)

release_introduction = "\n\n".join(introduction)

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

# ============================================================
# UPDATE EXISTING RELEASE DESCRIPTION
#
# Preserve existing release notes.
# Update introduction and assets independently.
# ============================================================

def replace_section(body, start, end, content, prepend=False):
    """
    Replace an existing marked section.

    If the section does not exist, insert it at the beginning
    or end of the release description.
    """

    section = f"{start}\n\n{content.strip()}\n\n{end}"

    pattern = (
        re.escape(start)
        + r".*?"
        + re.escape(end)
    )

    if re.search(pattern, body, flags=re.DOTALL):
        return re.sub(
            pattern,
            lambda match: section,
            body,
            count=1,
            flags=re.DOTALL,
        )

    if prepend:
        return section + "\n\n" + body.lstrip()

    return body.rstrip() + "\n\n" + section


# ============================================================
# UPDATE RELEASE INTRODUCTION
# ============================================================

body = replace_section(
    body,
    "<!-- GLE-INTRO-START -->",
    "<!-- GLE-INTRO-END -->",
    release_introduction,
    prepend=True,
)


# ============================================================
# UPDATE RELEASE ASSETS
# ============================================================

body = replace_section(
    body,
    "<!-- GLE-ASSETS-START -->",
    "<!-- GLE-ASSETS-END -->",
    "\n\n".join(sections[1:-1]),
)


# ============================================================
# WRITE RELEASE DESCRIPTION
# ============================================================

Path("release-notes.md").write_text(
    body.rstrip() + "\n",
    encoding="utf-8",
)

print("Updated release description.")

for platform, packages in platform_assets.items():
    print(f"{platform}: {len(packages)} packages")

for section, packages in additional_assets.items():
    print(f"{section}: {len(packages)} packages")