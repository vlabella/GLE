import json
import os
import re
from pathlib import Path
from datetime import datetime
import textwrap
from urllib.request import urlopen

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

GLE_ICON_STYLE    = "minimal"
GLE_ICON_FILENAME = "gle-icon-transparent.svg"
GLE_TAGLINE       = "Publication-quality scientific graphics through scripting."

BUILD_REPORTS = {
    "Windows": "windows-x64-vs2026-static",
    "macOS": "macos-arm64",
    "Debian": "debian-13-amd64",
}
# ============================================================
# RELEASE HIGHLIGHTS
#
# Read from docs/highlights-<tag>.txt
# ============================================================
tag = os.environ.get("RELEASE_TAG")

if not tag:
    raise RuntimeError("RELEASE_TAG environment variable is not set")

GLE_BANNER = f"""\
<img src="https://raw.githubusercontent.com/vlabella/GLE/{tag}/graphics/{GLE_ICON_STYLE}/{GLE_ICON_FILENAME}"
     alt="GLE Logo" width="80" align="left" hspace="12">

### GLE: {GLE_TAGLINE}

<br clear="all">
"""

highlights_file = Path("doc") / f"highlights-{tag}.md"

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
        "extensions": (".deb",".tar.gz"),
        "exclude": (),
    },
    "Ubuntu": {
        "match": ("ubuntu", "26.04"),
        "extensions": (".deb",".tar.gz"),
        "exclude": (),
    },

    "openSUSE": {
        "match": ("opensuse", "leap"),
        "extensions": (".rpm",".tar.gz"),
        "exclude": (),
    },

    "Fedora": {
        "match": ("fedora","43"),
        "extensions": (".rpm",".tar.gz"),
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


def collapsible_section(title, content):
    return "\n".join([
        "<details>",
        f"<summary><strong>{title}</strong></summary>",
        "",
        content.strip(),
        "",
        "</details>",
    ])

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
# EXTRACT VERSION-SPECIFIC CHANGELOG
#
# Entries in ChangeLog.txt must be separated by blank lines.
# Wrap lines to 88 characters, preserving indentation.
# ============================================================

def extract_changelog(filename, version, width=88):

    path = Path(filename)

    if not path.is_file():
        raise FileNotFoundError(f"Changelog not found: {path}")

    lines = path.read_text(encoding="utf-8").splitlines()

    selected = []
    found = False

    for line in lines:

        if not found:
            if version not in line:
                continue
            found = True

        elif not line.strip():
            break

        selected.append(line)

    if not found:
        raise RuntimeError(
            f"No changelog entry found for {version}"
        )

    wrapped_lines = []

    for line in selected:

        if not line.strip():
            wrapped_lines.append("")
            continue

        indent = line[:len(line) - len(line.lstrip())]
        content = line[len(indent):]

        if content.startswith("- "):
            subsequent = indent + "  "
        else:
            subsequent = indent

        wrapped = textwrap.fill(
            content,
            width=width,
            initial_indent=indent,
            subsequent_indent=subsequent,
            break_long_words=False,
            break_on_hyphens=False,
            replace_whitespace=False,
            drop_whitespace=True,
        )

        wrapped_lines.append(wrapped)

    return "\n".join(wrapped_lines).strip()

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
# MARKDOWN GENERATION
# ============================================================

def asset_link(name, url):
    # Escape Markdown-sensitive characters in filenames
    label = name.replace("\\", "\\\\")
    label = label.replace("[", "\\[")
    label = label.replace("]", "\\]")

    return f"- [{label}](<{url}>)"


def collapsible_assets_section(title, groups, show_headings=False):

    lines = []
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

    content = "\n".join(lines)

    return collapsible_section(title, content)


# ============================================================
# BUILD INFORMATION TABLE
# ============================================================

def build_information_table(reports):

    platforms = list(BUILD_REPORTS)

    def get_value(platform, section, key):

        report = reports.get(platform, {})

        return (
            report.get(section, {})
                  .get(key, "—")
        )

    def markdown_cell(value):
        return str(value).replace("|", "\\|").replace("\n", " ")

    rows = []

    rows.append(
        "| Component | " + " | ".join(platforms) + " |"
    )

    rows.append(
        "|---|" + "|".join(["---"] * len(platforms)) + "|"
    )

    def add_row(label, section, key):

        values = [
            markdown_cell(get_value(p, section, key))
            for p in platforms
        ]

        rows.append(
            f"| {label} | " + " | ".join(values) + " |"
        )

    # Platform information
    # add_row("Operating System", "Build Platform", "Operating System")
    add_row("OS Version", "Build Platform", "OS Version")
    add_row("Architecture", "Build Platform", "Target Architecture")
    add_row("Compiler", "Build Platform", "Compiler")

    # External libraries: union of all reported names
    libraries = sorted({
        name
        for report in reports.values()
        for name in report.get("External Libraries", {})
    }, key=str.casefold)

    for library in libraries:
        add_row(library, "External Libraries", library)

    return "\n".join(rows)

# ============================================================
# LOAD BUILD REPORTS FROM GITHUB RELEASE ASSETS
# ============================================================

def load_build_reports(assets, tag):

    reports = {}

    version = tag.removeprefix("v")

    for platform, identifier in BUILD_REPORTS.items():

        matching = [
            asset for asset in assets
            if (
                asset["name"].startswith(
                    f"gle-graphics-{version}-"
                )
                and identifier.lower() in asset["name"].lower()
                and asset["name"].endswith("-build-report.txt")
            )
        ]

        if not matching:
            raise RuntimeError(
                f"No build report asset found for {platform}"
            )

        if len(matching) > 1:
            raise RuntimeError(
                f"Multiple build reports found for {platform}"
            )

        asset = matching[0]

        # GitHub CLI release JSON uses url for the
        # browser download URL.
        url = asset["url"]

        print(f"Downloading {platform}: {asset['name']}")

        with urlopen(url, timeout=30) as response:
            text = response.read().decode("utf-8-sig")

        reports[platform] = parse_build_report(text)

    return reports

# ============================================================
# BUILD REPORT PARSER
# ============================================================

def parse_build_report(text):
    """
    Parse a GLE build report.

    Returns a JSON-serializable dictionary containing
    report sections and their key/value pairs.
    """

    result = {}
    section = "General"

    result[section] = {}

    for line in text.splitlines():

        line = line.strip()

        if not line:
            continue

        # Section headers
        if line.startswith("#"):

            header = line.lstrip("#").strip()

            if header.startswith("--"):
                section = header[2:].strip()
                result.setdefault(section, {})

            continue

        # Key/value pairs
        if ":" not in line:
            continue

        key, value = line.split(":", 1)

        key = key.strip()
        value = value.strip()

        result.setdefault(section, {})[key] = value

    return result
# end of functions

# ============================================================
# LOAD RELEASE INFORMATION
# ============================================================

with open("release.json", encoding="utf-8") as f:
    release = json.load(f)

body = release.get("body") or ""
assets = release.get("assets") or []

# ============================================================
# LOAD BUILD INFORMATION
# ============================================================

build_reports = load_build_reports(    assets,    tag,)
build_table = build_information_table(build_reports)

# ============================================================
# LOAD VERSION-SPECIFIC CHANGELOG
# ============================================================

CHANGELOG = extract_changelog(
    "doc/ChangeLog.txt",
    tag.removeprefix("v"),
    width=88,
)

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
    release_date = "Not yet published"


platform_assets = {
    platform: collect_assets(config)
    for platform, config in PREFERENCES.items()
}

additional_assets = {
    section: collect_assets(config)
    for section, config in ADDITIONAL.items()
}


# ============================================================
# GENERATE RELEASE INTRODUCTION
# ============================================================

introduction = [
    f"{GLE_BANNER}",
    f"**Date:** {release_date} **Version:** {version}"
]

introduction = [
    GLE_BANNER,
    f'<h3 align="center">'
    f'Release Report &nbsp;|&nbsp; '
    f'Version: {version} &nbsp;|&nbsp; '
    f'{release_date}'
    f'</h3>',
]

if RELEASE_HIGHLIGHTS:
    introduction.append(f"#### Highlighted Changes")
    introduction.append(RELEASE_HIGHLIGHTS)

release_introduction = "\n\n".join(introduction)

# ============================================================
# GENERATE RELEASE ASSET SECTIONS
# ============================================================

sections = [
    collapsible_assets_section(
        "Release Assets",
        platform_assets,
        show_headings=True,
    ),
]

for title, packages in additional_assets.items():

    sections.append(
        collapsible_assets_section(
            title,
            {title: packages},
        )
    )

# ============================================================
# GENERATE COMPLETE RELEASE DESCRIPTION
# ============================================================

release_sections = [
    release_introduction,
    collapsible_section(
        f"Build Information {version}",
        build_table + "\n\n" +
        "<small><em>"
        "Note: This table shows compiler and library versions for "
        "selected, up-to-date operating systems. Builds for additional "
        "operating systems, distributions, versions, and architectures "
        "are listed below in the Release Assets section."
        "</em></small>"
    ),
    collapsible_section(        "Complete List of Changes",        CHANGELOG,    ),
    *sections,
]

generated_content = "\n\n".join(release_sections)

# ============================================================
# UPDATE RELEASE DESCRIPTION
# ============================================================

body = replace_section(
    body,
    "<!-- GLE-RELEASE-START -->",
    "<!-- GLE-RELEASE-END -->",
    generated_content,
    prepend=True,
)

# ============================================================
# WRITE RELEASE DESCRIPTION
# ============================================================

Path("release-notes.md").write_text(
    body.rstrip() + "\n",
    encoding="utf-8",
)

# ============================================================
# PRINT SUMMARY
# ============================================================

print(f"Updated release description for {version}")
print(f"Release date: {release_date}")
print(f"Highlights: {highlights_file}")
print("Changelog: doc/ChangeLog.txt")

for platform, packages in platform_assets.items():
    print(f"{platform}: {len(packages)} packages")

for section, packages in additional_assets.items():
    print(f"{section}: {len(packages)} packages")