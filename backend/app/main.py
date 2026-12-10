"""Point d'entrée de l'API Sobrio.

    uvicorn app.main:app --reload          # http://localhost:8000/docs pour la doc interactive
"""

from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware

from app.core.config import settings
from app.routers import auth, carbon, energy, health, machines

app = FastAPI(
    title="Sobrio API",
    version="0.1.0",
    description=(
        "Supervision énergétique open source pour ateliers industriels : consommation par machine, "
        "gaspillages, électricité bas carbone."
    ),
)

app.add_middleware(
    CORSMiddleware,
    allow_origins=[settings.cors_origin],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

app.include_router(health.router)
app.include_router(machines.router, prefix="/api/machines", tags=["machines"])
app.include_router(energy.router, prefix="/api/energy", tags=["energy"])
app.include_router(carbon.router, prefix="/api/carbon", tags=["carbon"])
app.include_router(auth.router, prefix="/api/auth", tags=["auth"])
