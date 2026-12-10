"""Intensité carbone de l'électricité (éco2mix). Voir le wiki, page Cahier des charges §5."""

from datetime import UTC, datetime

from fastapi import APIRouter, HTTPException

from app.core.config import settings
from app.schemas import CarbonDay, CarbonPoint
from app.services.carbon import mock_day

router = APIRouter()


@router.get("/today", response_model=CarbonDay)
def today():
    """Intensité carbone (g CO2/kWh) du jour, par pas de 15 minutes."""
    if not settings.use_mock_eco2mix:
        # TODO: À implémenter par le développeur (SOB-020) — appeler settings.eco2mix_url avec httpx
        # (filtre sur la date du jour), parser avec services.carbon.parse_eco2mix et mettre en cache 15 min.
        raise HTTPException(status_code=501, detail="Pas encore implémenté (SOB-020)")
    points = [CarbonPoint(ts=s.ts, g_co2_per_kwh=s.g_co2_per_kwh) for s in mock_day(datetime.now(UTC))]
    return CarbonDay(mock=True, points=points)


@router.get("/best-window")
def best_window(hours: float = 2):
    # TODO: À implémenter par le développeur (SOB-022) — { start, end, avg_g_co2_per_kwh }
    raise HTTPException(status_code=501, detail="Pas encore implémenté (SOB-022)")
