from datetime import UTC, datetime, timedelta

from fastapi import APIRouter, Depends, HTTPException, Query
from sqlalchemy import select
from sqlalchemy.orm import Session

from app.core.db import get_db
from app.models import Machine, Measurement
from app.schemas import MachineLive, MachineOut, PowerPoint
from app.services.energy import machine_state

router = APIRouter()


@router.get("", response_model=list[MachineLive])
def list_machines(db: Session = Depends(get_db)):
    """Toutes les machines, avec leur dernière puissance connue et leur état (règle R-02)."""
    out = []
    for m in db.scalars(select(Machine).order_by(Machine.code)):
        last = db.scalars(
            select(Measurement).where(Measurement.machine_id == m.id).order_by(Measurement.ts.desc()).limit(1)
        ).first()
        # TODO: À implémenter par le développeur (SOB-019) — une seule requête (DISTINCT ON) au lieu d'une par machine
        state = machine_state(last.power_kw, m.nominal_kw, m.idle_kw) if last else "unknown"
        out.append(MachineLive(**MachineOut.model_validate(m).model_dump(),
                               last_power_kw=last.power_kw if last else None,
                               last_seen=last.ts if last else None, state=state))
    return out


@router.get("/{machine_id}", response_model=MachineOut)
def get_machine(machine_id: int):
    # TODO: À implémenter par le développeur (SOB-004) — renvoyer la machine ou 404
    raise HTTPException(status_code=501, detail="Pas encore implémenté (SOB-004)")


@router.get("/{machine_id}/power", response_model=list[PowerPoint])
def machine_power(machine_id: int, hours: int = Query(24, ge=1, le=24 * 14), db: Session = Depends(get_db)):
    """Courbe de puissance brute sur les `hours` dernières heures."""
    since = datetime.now(UTC) - timedelta(hours=hours)
    # TODO: À implémenter par le développeur (SOB-008) — sous-échantillonner (max 500 points) au-delà de 24 h
    rows = db.scalars(
        select(Measurement)
        .where(Measurement.machine_id == machine_id, Measurement.ts >= since)
        .order_by(Measurement.ts)
    ).all()
    return [PowerPoint(ts=r.ts, power_kw=r.power_kw) for r in rows]
