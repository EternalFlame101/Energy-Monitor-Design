from flask import Flask
from flask_cors import CORS
from .config import Config
from .routes.ingest import bp as ingest_bp
from .routes.api import bp as api_bp
from .routes.web import bp as web_bp
from .services import storage

def create_app():
    app = Flask(__name__, static_folder="static", template_folder="templates")
    app.config.from_object(Config())

    CORS(app, resources={r"/api/*": {"origins": "*"}})

    # Ensure data dir exists
    storage.ensure_data_dir(app.config["DATA_DIR"])

    # Blueprints
    app.register_blueprint(ingest_bp)           # POST /ingest
    app.register_blueprint(api_bp, url_prefix="/api")
    app.register_blueprint(web_bp)              # /

    return app