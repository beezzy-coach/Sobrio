"""Calculs d'énergie à partir de mesures de puissance. Aucune dépendance à la base ni à FastAPI.

Règles du cahier des charges (wiki, page Cahier des charges §4) :
- R-01 : puissances en kW, énergies en kWh, horodatages en UTC.
- R-02 : une machine est « à l'arrêt » sous 5 % de sa puissance nominale, « à vide » entre 5 % et
  IDLE_MARGIN × sa puissance à vide, « en production » au-delà.
- R-03 : hors des horaires d'ouverture, toute énergie au-dessus du talon de l'atelier est du gaspillage.
"""

from __future__ import annotations

from collections.abc import Sequence
from dataclasses import dataclass
from datetime import datetime

OFF_RATIO = 0.05
IDLE_MARGIN = 1.3


@dataclass(frozen=True)
class Sample:
    ts: datetime
    power_kw: float


def machine_state(power_kw: float, nominal_kw: float, idle_kw: float) -> str:
    """État d'une machine selon sa puissance instantanée (règle R-02).

    >>> machine_state(0.2, nominal_kw=30, idle_kw=4)
    'off'
    >>> machine_state(4.5, nominal_kw=30, idle_kw=4)
    'idle'
    >>> machine_state(22, nominal_kw=30, idle_kw=4)
    'running'
    """
    if power_kw < OFF_RATIO * nominal_kw:
        return "off"
    if power_kw <= IDLE_MARGIN * idle_kw:
        return "idle"
    return "running"


def energy_kwh(samples: Sequence[Sample]) -> float:
    """Énergie consommée (kWh) par la méthode des trapèzes. Les échantillons doivent être triés.

    >>> from datetime import UTC, datetime, timedelta
    >>> t0 = datetime(2026, 12, 1, 8, tzinfo=UTC)
    >>> energy_kwh([Sample(t0, 10), Sample(t0 + timedelta(hours=1), 10)])
    10.0
    >>> energy_kwh([Sample(t0, 0), Sample(t0 + timedelta(minutes=30), 20)])
    5.0
    >>> energy_kwh([])
    0.0
    """
    total = 0.0
    for a, b in zip(samples, samples[1:], strict=False):
        hours = (b.ts - a.ts).total_seconds() / 3600
        # TODO: À implémenter par le développeur (SOB-007) — ignorer les trous de plus de MAX_GAP
        # (capteur déconnecté) au lieu d'interpoler sur des heures entières.
        total += (a.power_kw + b.power_kw) / 2 * hours
    return round(total, 3)


def idle_energy_kwh(samples: Sequence[Sample], nominal_kw: float, idle_kw: float) -> float:
    """Énergie consommée pendant que la machine tourne « à vide » (règle R-02)."""
    # TODO: À implémenter par le développeur (SOB-006)
    # Même principe que energy_kwh, mais ne compter que les intervalles où machine_state(...) == "idle".
    # Retirer le @pytest.mark.skip de tests/test_energy.py une fois fait.
    raise NotImplementedError("SOB-006")


def is_open(ts_local: datetime, opening_hour: int, closing_hour: int, works_on_saturday: bool) -> bool:
    """L'atelier est-il ouvert à cette heure locale ?

    >>> from datetime import datetime
    >>> is_open(datetime(2026, 12, 7, 10), 6, 21, False)   # lundi 10 h
    True
    >>> is_open(datetime(2026, 12, 7, 23), 6, 21, False)   # lundi 23 h
    False
    >>> is_open(datetime(2026, 12, 12, 10), 6, 21, False)  # samedi
    False
    """
    weekday = ts_local.weekday()
    if weekday == 6 or (weekday == 5 and not works_on_saturday):
        return False
    # TODO: À implémenter par le développeur (SOB-013) — jours fériés français (sans dépendance externe)
    return opening_hour <= ts_local.hour < closing_hour
