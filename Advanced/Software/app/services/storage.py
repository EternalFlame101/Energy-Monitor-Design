import json, os, threading, time
from pathlib import Path
from typing import Dict, Any, Iterable

_lock = threading.Lock()

def ensure_data_dir(data_dir: Path):
    data_dir.mkdir(parents=True, exist_ok=True)

def _today_filename(data_dir: Path) -> Path:
    date = time.strftime("%Y%m%d")
    return data_dir / f"telemetry-{date}.ndjson"

def _roll_if_big(path: Path, max_mb: int) -> Path:
    try:
        size_mb = path.stat().st_size / (1024*1024)
    except FileNotFoundError:
        return path
    if size_mb < max_mb:
        return path
    # roll with a suffix -1, -2, ...
    i = 1
    while True:
        alt = path.with_name(f"{path.stem}-{i}{path.suffix}")
        if not alt.exists():
            return alt
        i += 1

def append_reading(data_dir: Path, reading: Dict[str, Any], max_file_mb: int = 50) -> Path:
    """Append one JSON object as a line; return file path used."""
    with _lock:
        path = _today_filename(data_dir)
        path = _roll_if_big(path, max_file_mb)
        # write line-buffered
        with path.open("a", encoding="utf-8") as f:
            f.write(json.dumps(reading, separators=(",", ":"), ensure_ascii=False))
            f.write("\n")
        return path

def stream_today(data_dir: Path) -> Iterable[str]:
    """Yield lines from today's file (for downloads)."""
    path = _today_filename(data_dir)
    if not path.exists():
        return
    with path.open("r", encoding="utf-8") as f:
        for line in f:
            yield line