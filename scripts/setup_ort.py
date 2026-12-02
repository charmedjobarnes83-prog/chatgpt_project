"""Install only Linux x64 native ORT headers/library from Microsoft's NuGet package.
Run with Python 3 in Ubuntu. Downloads stay under ignored deps/; no system install.
"""
import hashlib
import io
import json
import platform
from pathlib import Path
import shutil
import urllib.request
import zipfile

VERSION = "1.22.0"
URL = ("https://api.nuget.org/v3-flatcontainer/microsoft.ml.onnxruntime/"
       f"{VERSION}/microsoft.ml.onnxruntime.{VERSION}.nupkg")


def main():
    if platform.system() != "Linux" or platform.machine() not in ("x86_64", "AMD64"):
        raise RuntimeError("Run this script in x86_64 Ubuntu/WSL, not Windows")
    project = Path(__file__).resolve().parents[1]
    root = project / "deps" / "onnxruntime"
    manifest = root / "source.json"
    if (manifest.exists() and json.loads(manifest.read_text())["version"] == VERSION
            and (root / "include/onnxruntime_cxx_api.h").is_file()
            and (root / "lib/libonnxruntime.so").is_file()
            and (root / "lib/libonnxruntime.so.1").is_file()):
        print(f"ORT {VERSION} already installed: {root}")
        return
    print(f"Downloading Microsoft native CPU package {VERSION} ...", flush=True)
    request = urllib.request.Request(URL, headers={"User-Agent": "infer-pipeline-learning"})
    with urllib.request.urlopen(request, timeout=120) as response:
        data = response.read()
    # Use exact expected paths; never blindly extract an archive into the project.
    with zipfile.ZipFile(io.BytesIO(data)) as archive:
        headers = [name for name in archive.namelist()
                   if name.startswith("build/native/include/") and name.endswith(".h")]
        library = "runtimes/linux-x64/native/libonnxruntime.so"
        if not headers or library not in archive.namelist():
            raise RuntimeError("Unexpected official package layout; installation stopped")
        (root / "include").mkdir(parents=True, exist_ok=True)
        (root / "lib").mkdir(parents=True, exist_ok=True)
        for name in headers:
            (root / "include" / Path(name).name).write_bytes(archive.read(name))
        binary = root / "lib/libonnxruntime.so"
        binary.write_bytes(archive.read(library))
        # NuGet stores an unversioned filename; the ELF SONAME uses .so.1.
        shutil.copyfile(binary, root / "lib/libonnxruntime.so.1")
        for name in archive.namelist():
            if Path(name).name.upper() in ("LICENSE", "LICENSE.TXT", "THIRD_PARTY_NOTICES.TXT"):
                (root / Path(name).name).write_bytes(archive.read(name))
    manifest.write_text(json.dumps({"version": VERSION, "url": URL,
                                  "sha256": hashlib.sha256(data).hexdigest()}, indent=2) + "\n")
    print(f"Installed: {root}")
    print("Next: cmake -S . -B build/simple")


if __name__ == "__main__":
    try:
        main()
    except Exception as error:
        raise SystemExit(f"ORT setup failed: {error}")
