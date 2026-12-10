"""Simulateur d'usine : publie la puissance de chaque machine sur MQTT, comme le ferait un compteur.

    python -m app.simulator          # lancé automatiquement par docker compose

Topic : sobrio/<atelier>/<machine>/power — message JSON {"ts": "...Z", "power_kw": 12.3}
Les profils sont déterministes (même graine) : toute l'équipe voit les mêmes courbes.
Voir le wiki, page « Simulateur et protocoles ».
"""

from __future__ import annotations

import json
import math
import random
import time
from datetime import UTC, datetime, timedelta
from zoneinfo import ZoneInfo

from app.core.config import settings

PARIS = ZoneInfo("Europe/Paris")
PUBLISH_EVERY_S = 5


def simulated_power(kind: str, nominal_kw: float, idle_kw: float, ts: datetime, rng: random.Random) -> float:
    """Puissance simulée d'une machine à l'instant ts (UTC), selon son type et les horaires d'atelier."""
    local = ts.astimezone(PARIS)
    h = local.hour + local.minute / 60
    weekday = local.weekday() < 5
    working = weekday and 6 <= h < 21
    noise = rng.uniform(-0.05, 0.05)
    if kind == "compressor":
        # Fuites d'air : le compresseur ne s'arrête jamais complètement (gaspillage à détecter, SOB-012)
        base = nominal_kw * (0.75 if working else 0.22)
    elif kind == "oven":
        # Four : préchauffe dès 4 h, reste chaud le soir si on oublie de l'éteindre (un jour sur trois)
        forgotten = local.day % 3 == 0
        base = nominal_kw * (0.9 if 4 <= h < 21 and weekday else (0.35 if forgotten else 0.02))
    elif kind == "cnc":
        cycle = math.sin(ts.timestamp() / 300) > -0.2
        base = (nominal_kw * 0.8 if cycle else idle_kw) if working else (idle_kw if weekday else 0.0)
    elif kind == "press":
        base = nominal_kw * (0.95 if rng.random() < 0.15 else 0.3) if working else 0.0
    elif kind == "hvac":
        base = nominal_kw * (0.6 if working else 0.25)
    else:  # lighting
        base = nominal_kw * (1.0 if working else 0.1)
    return round(max(0.0, base * (1 + noise)), 2)


def main() -> None:  # pragma: no cover - boucle infinie, lancée par docker compose
    import paho.mqtt.client as mqtt

    from app.core.db import SessionLocal
    from app.models import Machine

    machines: list[tuple[str, str, str, float, float]] = []
    while not machines:  # attend que le seed ait créé les machines
        with SessionLocal() as db:
            machines = [(m.code, m.workshop.code, m.kind.value, m.nominal_kw, m.idle_kw) for m in db.query(Machine)]
        if not machines:
            time.sleep(3)
    skipped = {code.strip() for code in settings.simulator_skip.split(",") if code.strip()}
    machines = [m for m in machines if m[0] not in skipped]
    if skipped:
        print("Simulateur : machines laissées à la passerelle Modbus :", ", ".join(sorted(skipped)))
    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="sobrio-simulator")
    client.connect(settings.mqtt_host, settings.mqtt_port)
    client.loop_start()
    rng = random.Random(7)
    sim_time = datetime.now(UTC)
    print(f"Simulateur : {len(machines)} machines, une mesure toutes les {PUBLISH_EVERY_S} s")
    while True:
        for code, workshop, kind, nominal, idle in machines:
            payload = {"ts": sim_time.isoformat().replace("+00:00", "Z"),
                       "power_kw": simulated_power(kind, nominal, idle, sim_time, rng)}
            client.publish(f"{settings.mqtt_topic_prefix}/{workshop}/{code}/power", json.dumps(payload))
        # TODO: À implémenter par le développeur (SOB-015) — exposer aussi les machines en Modbus TCP
        sim_time += timedelta(seconds=PUBLISH_EVERY_S * settings.simulator_speed)
        time.sleep(PUBLISH_EVERY_S)


if __name__ == "__main__":
    main()
