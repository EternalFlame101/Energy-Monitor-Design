import json, time
from flask import Blueprint, jsonify, Response, current_app, send_file
from . import web  # just to ensure package import
from ..services.bus import bus
from ..services import storage

bp = Blueprint("api", __name__)

@bp.get("/latest")
def latest():
    m = bus.latest()
    return jsonify(m or {})

@bp.get("/stream")
def stream():
    q = bus.subscribe()
    def gen():
        try:
            while True:
                item = q.get()
                yield f"data: {item}\n\n"
        finally:
            bus.unsubscribe(q)
    return Response(gen(), mimetype="text/event-stream")

@bp.get("/download/today.ndjson")
def download_today():
    # Stream today's NDJSON back to the client
    def generate():
        for line in storage.stream_today(current_app.config["DATA_DIR"]) or []:
            yield line
    return Response(generate(), mimetype="application/x-ndjson")