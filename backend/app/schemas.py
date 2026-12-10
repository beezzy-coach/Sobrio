"""Schémas Pydantic exposés par l'API."""

from datetime import datetime

from pydantic import BaseModel, ConfigDict


class MachineOut(BaseModel):
    model_config = ConfigDict(from_attributes=True)

    id: int
    code: str
    name: str
    kind: str
    workshop_id: int
    nominal_kw: float
    idle_kw: float


class MachineLive(MachineOut):
    last_power_kw: float | None
    last_seen: datetime | None
    state: str  # off | idle | running | unknown


class PowerPoint(BaseModel):
    ts: datetime
    power_kw: float


class MachineEnergy(BaseModel):
    machine_id: int
    code: str
    name: str
    energy_kwh: float
    idle_kwh: float | None  # None tant que SOB-006 n'est pas fait


class EnergySummary(BaseModel):
    day: str
    total_kwh: float
    off_hours_kwh: float | None  # None tant que SOB-012 n'est pas fait
    co2_kg: float | None         # None tant que SOB-021 n'est pas fait
    hourly_kwh: list[float]      # 24 valeurs, de 0 h à 23 h (heure de Paris)
    machines: list[MachineEnergy]


class CarbonPoint(BaseModel):
    ts: datetime
    g_co2_per_kwh: float


class CarbonDay(BaseModel):
    mock: bool
    points: list[CarbonPoint]
