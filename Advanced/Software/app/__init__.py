from flask import Flask
from .config import Config

def create_app():
    app = Flask(__name__)
    app.config.from_object(Config)

    # Blueprints
    from .routes.api import bp as api_bp
    from .routes.web import bp as web_bp

    app.register_blueprint(api_bp, url_prefix="/api")
    app.register_blueprint(web_bp)

    @app.get("/health")
    def health():
        return {"status": "ok"}, 200

    return app