"""Download the pinned public YOLOv8n ONNX export, using Python standard library."""
import hashlib
from pathlib import Path
import urllib.request

URL = "https://huggingface.co/unileon-robotics/YOLO8-ONNX/resolve/1aea695/yolov8n.onnx"
SHA256 = "fa2c856b0effedce4f49fffd121f438247a64c8f633bf0e6d5e5960e869ccc5a"


def main():
    target = Path(__file__).resolve().parents[1] / "models/yolov8n.onnx"
    if target.exists():
        if hashlib.sha256(target.read_bytes()).hexdigest() == SHA256:
            print(f"Model already verified: {target}")
            return
        raise RuntimeError("Existing model has a different hash; not overwriting")
    print("Downloading public YOLOv8n ONNX (~13 MB) ...", flush=True)
    with urllib.request.urlopen(URL, timeout=120) as response:
        data = response.read()
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise RuntimeError("Model SHA256 mismatch; no model saved")
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes(data)
    print(f"Verified and saved: {target}")


if __name__ == "__main__":
    try:
        main()
    except Exception as error:
        raise SystemExit(f"Download failed: {error}")
