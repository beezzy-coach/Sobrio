from datetime import date, datetime, time, timedelta
from zoneinfo import ZoneInfo

from fastapi import APIRouter, Depends, Query
from sqlalchemy import select
from sqlalchemy.orm import Session

from app.core.db import get_db
from app.models import Machine, Measurement
from app.schemas import EnergySummary, MachineEnergy
from app.services.energy import Sample, energy_kwh

router = APIRouter()
PARIS = ZoneInfo("Europe/Paris")


@router.get("/summary", response_model=EnergySummary)
def summary(day: date | None = Query(None, description="Jour (heure de Paris), aujourd'hui par défaut"),
            db: Session = Depends(get_db)):
    """Bilan énergétique d'une journée : total, profil horaire et détail par machine."""
    day = day or datetime.now(PARIS).date()
    start = datetime.combine(day, time.min, PARIS)
    end = start + timedelta(days=1)
    hourly = [0.0] * 24
    per_machine = []
    for m in db.scalars(select(Machine).order_by(Machine.code)):
        rows = db.scalars(
            select(Measurement)
            .where(Measurement.machine_id == m.id, Measurement.ts >= start, Measurement.ts < end)
            .order_by(Measurement.ts)
        ).all()
        samples = [Sample(r.ts, r.power_kw) for r in rows]
        for a, b in zip(samples, samples[1:], strict=False):
            hourly[a.ts.astimezone(PARIS).hour] += energy_kwh([a, b])
        # TODO: À implémenter par le développeur (SOB-006) — idle_kwh avec services.energy.idle_energy_kwh
        per_machine.append(MachineEnergy(machine_id=m.id, code=m.code, name=m.name,
                                         energy_kwh=energy_kwh(samples), idle_kwh=None))
    # TODO: À implémenter par le développeur (SOB-012) — off_hours_kwh (règle R-03)
    # TODO: À implémenter par le développeur (SOB-021) — co2_kg à partir de l'intensité carbone du jour
    return EnergySummary(
        day=day.isoformat(),
        total_kwh=round(sum(x.energy_kwh for x in per_machine), 1),
        off_hours_kwh=None,
        co2_kg=None,
        hourly_kwh=[round(x, 2) for x in hourly],
        machines=per_machine,
    )
