from flask import Blueprint, request, jsonify, current_app
from ..services import storage
from ..services.bus import bus
import time

bp = Blueprint("ingest", __name__)

@bp.post("/ingest")
def ingest():
    # simple header auth for LAN demo
    if request.headers.get("X-Auth") != current_app.config["API_KEY"]:
        return "unauthorized", 401
    if not request.is_json:
        return "expected application/json", 415

    data = request.get_json(silent=True)
    if not data:
        return "bad json", 400

    # Validate & convert scalars
    try:
        device   = str(data["device"])
        seq      = int(data["seq"])
        vrms_mV  = int(data["vrms_mV"])
        irms_mA  = int(data["irms_mA"])
        pavg_cW  = int(data["pavg_cW"])
        t_ms     = int(data.get("t_ms")) if "t_ms" in data else None
    except (KeyError, ValueError, TypeError):
        return "missing/invalid scalar fields", 400

    # Validate & convert arrays
    voltage_points = data.get("voltagePoints", [])
    current_points = data.get("currentPoints", [])
    power_points   = data.get("powerPoints", [])
    time_points    = data.get("time", [])

    # Ensure all arrays have same length
    lengths = [len(lst) for lst in [voltage_points, current_points, power_points, time_points]]
    if lengths and len(set(lengths)) != 1:
        return "arrays must all have the same length", 400

    msg = {
        "device": device,
        "seq": seq,
        "Vrms_V": vrms_mV / 1000.0,
        "Irms_A": irms_mA / 1000.0,
        "Pavg_W": pavg_cW / 100.0,
        "t_ms": t_ms if t_ms is not None else 0,
        "ts": time.time(),
        "voltagePoints": voltage_points,
        "currentPoints": current_points,
        "powerPoints": power_points,
        "timePoints": time_points
    }

    # 1) append to today's NDJSON
    storage.append_reading(current_app.config["DATA_DIR"], msg, current_app.config["MAX_FILE_MB"])

    # 2) publish to live subscribers (SSE)
    bus.publish(msg)

    return jsonify({"ok": True})
