from datetime import UTC, datetime, timedelta

import pytest

from app.ingest import parse_message
from app.services.energy import Sample, energy_kwh, idle_energy_kwh

T0 = datetime(2026, 12, 1, 8, tzinfo=UTC)


def test_energy_constant_power():
    samples = [Sample(T0 + timedelta(minutes=5 * i), 12.0) for i in range(13)]  # 1 h à 12 kW
    assert energy_kwh(samples) == pytest.approx(12.0)


def test_parse_message():
    code, ts, power = parse_message("sobrio/USI/CNC-01/power", b'{"ts": "2026-12-01T08:00:00Z", "power_kw": 3}')
    assert (code, ts, power) == ("CNC-01", T0, 3.0)


@pytest.mark.skip(reason="SOB-006 : à implémenter")
def test_idle_energy_only_counts_idle_intervals():
    # 30 min à vide (4 kW) puis 30 min en production (25 kW) pour une machine 30 kW / 4 kW à vide
    samples = [Sample(T0 + timedelta(minutes=5 * i), 4.0 if i <= 6 else 25.0) for i in range(13)]
    assert idle_energy_kwh(samples, nominal_kw=30, idle_kw=4) == pytest.approx(2.0, abs=0.3)
