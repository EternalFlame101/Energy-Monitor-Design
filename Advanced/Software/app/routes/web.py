# app/routes/web.py
from flask import Blueprint, render_template

bp = Blueprint("web", __name__)

@bp.get("/")
def home():
    return render_template("index.html", title="Home")

@bp.get("/view")
def view():
    return render_template("view.html", title="Live View")

@bp.get("/log")
def log():
    return render_template("log.html", title="Logs")

@bp.get("/settings")
def settings():
    return render_template("settings.html", title="Settings")