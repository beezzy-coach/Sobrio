"""Données de démo : un atelier de mécanique et 14 jours de mesures FACTICES (pas de 5 minutes).

    python -m app.seed

Idempotent : on peut le relancer sans créer de doublons (tout est recréé à neuf).
"""

from __future__ import annotations

import random
from datetime import UTC, datetime, timedelta

from sqlalchemy import delete

from app.core.db import SessionLocal
from app.models import Machine, MachineKind, Measurement, User, Workshop
from app.simulator import simulated_power

DAYS_OF_HISTORY = 14
STEP = timedelta(minutes=5)

MACHINES = [
    # code, nom, type, atelier, kW nominal, kW à vide
    ("CMP-01", "Compresseur à vis 37 kW", MachineKind.COMPRESSOR, "USI", 37, 9),
    ("FOUR-01", "Four de revenu", MachineKind.OVEN, "TTH", 60, 12),
    ("CNC-01", "Centre d'usinage DMG 1", MachineKind.CNC, "USI", 25, 4),
    ("CNC-02", "Centre d'usinage DMG 2", MachineKind.CNC, "USI", 25, 4),
    ("TOUR-01", "Tour CN", MachineKind.CNC, "USI", 15, 2.5),
    ("PRS-01", "Presse hydraulique 200 t", MachineKind.PRESS, "EMB", 45, 6),
    ("CTA-01", "Centrale de traitement d'air", MachineKind.HVAC, "USI", 18, 5),
    ("ECL-01", "Éclairage de l'atelier", MachineKind.LIGHTING, "USI", 6, 0.6),
]
WORKSHOPS = [("USI", "Usinage"), ("TTH", "Traitement thermique"), ("EMB", "Emboutissage")]


def run() -> None:
    rng = random.Random(42)
    now = datetime.now(UTC).replace(second=0, microsecond=0)
    start = now - timedelta(days=DAYS_OF_HISTORY)
    with SessionLocal() as db:
        for table in (Measurement, Machine, Workshop, User):
            db.execute(delete(table))
        db.add(User(id=1, email="demo@sobrio.dev", first_name="Nadia"))
        shops = {code: Workshop(code=code, name=name) for code, name in WORKSHOPS}
        db.add_all(shops.values())
        db.flush()
        machines = []
        for code, name, kind, shop, nominal, idle in MACHINES:
            m = Machine(code=code, name=name, kind=kind, workshop_id=shops[shop].id,
                        nominal_kw=nominal, idle_kw=idle)
            db.add(m)
            machines.append(m)
        db.flush()
        rows = []
        ts = start
        while ts <= now:
            for m in machines:
                rows.append({"machine_id": m.id, "ts": ts,
                             "power_kw": simulated_power(m.kind.value, m.nominal_kw, m.idle_kw, ts, rng)})
            ts += STEP
        db.execute(Measurement.__table__.insert(), rows)
        db.commit()
    print(f"Seed OK : {len(MACHINES)} machines, {len(rows)} mesures factices sur {DAYS_OF_HISTORY} jours")


if __name__ == "__main__":
    run()
