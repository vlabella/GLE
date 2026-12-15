import io
import json
import os
import urllib.request
import zipfile

from pathlib import Path

# ============================================================
# CONFIGURATION
# ============================================================

REPOSITORY = "vlabella/GLE"

RELEASE_TAG = os.environ["RELEASE_TAG"]
GITHUB_TOKEN = os.environ["GITHUB_TOKEN"]

OUTPUT_DIR = Path("build-reports")

PLATFORMS = ("windows", "macos", "debian")


# ============================================================
# GITHUB API
# ============================================================

def github_api(endpoint):

    request = urllib.request.Request(
        f"https://api.github.com/{endpoint}",
        headers={
            "Authorization": f"Bearer {GITHUB_TOKEN}",
            "Accept": "application/vnd.github+json",
            "X-GitHub-Api-Version": "2022-11-28",
        },
    )

    with urllib.request.urlopen(request) as response:
        return json.load(response)


# ============================================================
# FIND BUILD REPORT ARTIFACTS
# ============================================================

def find_build_reports():

    selected = {}

    page = 1

    while True:

        data = github_api(
            f"repos/{REPOSITORY}/actions/artifacts"
            f"?per_page=100&page={page}"
        )

        artifacts = data.get("artifacts", [])

        if not artifacts:
            break

        for artifact in artifacts:

            name = artifact["name"].lower()

            if artifact.get("expired"):
                continue

            if RELEASE_TAG.lower() not in name:
                continue

            if "build-report" not in name:
                continue

            if not any(os_name in name for os_name in PLATFORMS):
                continue

            # Keep the newest artifact for each exact name.
            previous = selected.get(name)

            if (
                previous is None
                or artifact["created_at"] > previous["created_at"]
            ):
                selected[name] = artifact

        page += 1

    return sorted(
        selected.values(),
        key=lambda artifact: artifact["name"].lower()
    )


# ============================================================
# DOWNLOAD AND EXTRACT ARTIFACT
# ============================================================

def download_artifact(artifact):

    artifact_id = artifact["id"]
    artifact_name = artifact["name"]

    print(f"Downloading: {artifact_name}")

    url = (
        f"https://api.github.com/repos/{REPOSITORY}"
        f"/actions/artifacts/{artifact_id}/zip"
    )

    request = urllib.request.Request(
        url,
        headers={
            "Authorization": f"Bearer {GITHUB_TOKEN}",
            "Accept": "application/vnd.github+json",
            "X-GitHub-Api-Version": "2022-11-28",
        },
    )

    with urllib.request.urlopen(request) as response:
        archive_data = response.read()

    destination = OUTPUT_DIR / artifact_name

    destination.mkdir(parents=True, exist_ok=True)

    with zipfile.ZipFile(io.BytesIO(archive_data)) as archive:

        for member in archive.infolist():

            if member.is_dir():
                continue

            if not member.filename.lower().endswith(".txt"):
                continue

            # Flatten paths and avoid unsafe archive paths.
            filename = Path(member.filename).name

            output = destination / filename

            output.write_bytes(archive.read(member))

            print(f"  Extracted: {output}")


# ============================================================
# MAIN
# ============================================================

def main():

    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)

    artifacts = find_build_reports()

    print(f"Release: {RELEASE_TAG}")
    print(f"Matching build reports: {len(artifacts)}")

    for artifact in artifacts:
        download_artifact(artifact)

    print("Build report download complete.")


if __name__ == "__main__":
    main()