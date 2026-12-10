"""Intensité carbone de l'électricité française (données éco2mix de RTE, publiées sur ODRÉ).

Aucune dépendance à la base ni à FastAPI : le client HTTP est dans app/routers/carbon.py.
"""

from __future__ import annotations

import math
from collections.abc import Sequence
from dataclasses import dataclass
from datetime import UTC, datetime, timedelta


@dataclass(frozen=True)
class CarbonSample:
    ts: datetime
    g_co2_per_kwh: float


def mock_day(day: datetime) -> list[CarbonSample]:
    """Courbe factice mais réaliste : plus carbonée le matin et en début de soirée (pointe).

    >>> pts = mock_day(datetime(2026, 12, 1, tzinfo=UTC))
    >>> len(pts), min(p.g_co2_per_kwh for p in pts) > 0
    (96, True)
    """
    start = day.replace(hour=0, minute=0, second=0, microsecond=0)
    out = []
    for i in range(96):  # pas de 15 minutes
        ts = start + timedelta(minutes=15 * i)
        h = ts.hour + ts.minute / 60
        value = 32 + 18 * math.exp(-((h - 8.5) ** 2) / 4) + 26 * math.exp(-((h - 19) ** 2) / 3)
        out.append(CarbonSample(ts, round(value, 1)))
    return out


def parse_eco2mix(records: list[dict]) -> list[CarbonSample]:
    """Transforme les enregistrements de l'API ODRÉ en échantillons triés (les lignes sans taux sont ignorées).

    >>> parse_eco2mix([{"date_heure": "2026-12-01T09:15:00+00:00", "taux_co2": 41},
    ...                {"date_heure": "2026-12-01T09:00:00+00:00", "taux_co2": None}])
    [CarbonSample(ts=datetime.datetime(2026, 12, 1, 9, 15, tzinfo=datetime.timezone.utc), g_co2_per_kwh=41.0)]
    """
    out = [
        CarbonSample(datetime.fromisoformat(r["date_heure"]).astimezone(UTC), float(r["taux_co2"]))
        for r in records
        if r.get("taux_co2") is not None
    ]
    return sorted(out, key=lambda s: s.ts)


def best_window(samples: Sequence[CarbonSample], duration: timedelta) -> tuple[datetime, float] | None:
    """Créneau de `duration` dont l'intensité carbone moyenne est la plus basse : (début, moyenne)."""
    # TODO: À implémenter par le développeur (SOB-022)
    # Fenêtre glissante sur les échantillons (pas de 15 min). Renvoyer None si la série est trop courte.
    # Ajouter des doctests : série constante, creux au milieu, série trop courte.
    raise NotImplementedError("SOB-022")
