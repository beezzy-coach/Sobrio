"""Configuration lue dans les variables d'environnement (voir .env.example)."""

from pydantic_settings import BaseSettings, SettingsConfigDict


class Settings(BaseSettings):
    model_config = SettingsConfigDict(env_file=".env", extra="ignore")

    database_url: str = "postgresql+psycopg://sobrio:sobrio@localhost:5432/sobrio"
    cors_origin: str = "http://localhost:5173"

    # Authentification (SOB-030)
    jwt_secret: str = "change-me-in-dev"
    jwt_expires_hours: int = 24

    # MQTT : le simulateur publie, l'ingestion écoute
    mqtt_host: str = "localhost"
    mqtt_port: int = 1883
    mqtt_topic_prefix: str = "sobrio"
    simulator_speed: float = 1.0
    # Machines laissées à un vrai compteur (ou au compteur simulé en C++), séparées par des virgules
    simulator_skip: str = ""

    # éco2mix : intensité carbone de l'électricité française (SOB-020)
    use_mock_eco2mix: bool = True
    eco2mix_url: str = (
        "https://odre.opendatasoft.com/api/explore/v2.1/catalog/datasets/eco2mix-national-tr/records"
    )


settings = Settings()
