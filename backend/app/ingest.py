"""Ingestion : écoute les topics MQTT du simulateur (ou de vrais compteurs) et écrit les mesures en base.

    python -m app.ingest             # lancé automatiquement par docker compose
"""

from __future__ import annotations

import json
import time
from datetime import datetime

from app.core.config import settings


def parse_message(topic: str, payload: bytes) -> tuple[str, datetime, float]:
    """Extrait (code machine, horodatage, puissance) d'un message MQTT.

    >>> parse_message("sobrio/A1/CMP-01/power", b'{"ts": "2026-12-01T08:00:00Z", "power_kw": 12.5}')
    ('CMP-01', datetime.datetime(2026, 12, 1, 8, 0, tzinfo=datetime.timezone.utc), 12.5)
    """
    # TODO: À implémenter par le développeur (SOB-016) — valider le message (Pydantic) : puissance négative,
    # date dans le futur, JSON invalide → journaliser et ignorer au lieu de lever une exception.
    parts = topic.split("/")
    data = json.loads(payload)
    ts = datetime.fromisoformat(data["ts"].replace("Z", "+00:00"))
    return parts[2], ts, float(data["power_kw"])


def main() -> None:  # pragma: no cover - boucle infinie, lancée par docker compose
    import paho.mqtt.client as mqtt
    from sqlalchemy import select

    from app.core.db import SessionLocal
    from app.models import Machine, Measurement

    ids: dict[str, int] = {}
    while not ids:  # attend que le seed ait créé les machines
        with SessionLocal() as db:
            ids = {code: mid for mid, code in db.execute(select(Machine.id, Machine.code))}
        if not ids:
            time.sleep(3)

    def on_message(_client, _userdata, msg) -> None:
        code, ts, power = parse_message(msg.topic, msg.payload)
        if code not in ids:
            return
        # TODO: À implémenter par le développeur (SOB-018) — écrire par lots (toutes les N mesures ou
        # toutes les X secondes) plutôt qu'une transaction par message.
        with SessionLocal() as db:
            db.add(Measurement(machine_id=ids[code], ts=ts, power_kw=power))
            db.commit()

    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="sobrio-ingestor")
    client.on_message = on_message
    client.connect(settings.mqtt_host, settings.mqtt_port)
    client.subscribe(f"{settings.mqtt_topic_prefix}/+/+/power")
    print("Ingestion : à l'écoute de", f"{settings.mqtt_topic_prefix}/+/+/power")
    client.loop_forever()


if __name__ == "__main__":
    main()
