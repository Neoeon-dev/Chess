import requests
from pathlib import Path

STYLE = "cburnett"

folder = Path("pieces") / STYLE
folder.mkdir(parents=True, exist_ok=True)

base = "https://raw.githubusercontent.com/lichess-org/lila/master/public/piece"

for color in "wb":
    for piece in "KQRBNP":
        name = f"{color}{piece}.svg"
        url = f"{base}/{STYLE}/{name}"

        response = requests.get(url, timeout=15)

        if response.ok:
            (folder / name.lower()).write_bytes(response.content)
            print(f"Downloaded {name}")
        else:
            print(f"Failed {name}: {response.status_code}")

print("Done!")