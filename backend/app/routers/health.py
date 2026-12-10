from fastapi import APIRouter, Depends
from fastapi.responses import JSONResponse
from sqlalchemy.orm import Session

from app.core.db import get_db, ping

router = APIRouter()


@router.get("/health", tags=["health"])
def health(db: Session = Depends(get_db)):
    """Vérifie que l'API répond et que la base est joignable."""
    try:
        ping(db)
        return {"status": "ok", "database": "up", "version": "0.1.0"}
    except Exception:
        return JSONResponse(status_code=503, content={"status": "degraded", "database": "down", "version": "0.1.0"})
