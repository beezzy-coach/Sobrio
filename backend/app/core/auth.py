"""Identification de l'utilisateur courant.

Tant que l'authentification n'existe pas (SOB-030), toutes les requêtes sont faites
au nom du responsable énergie de démo créé par le seed (id = 1).
"""

from fastapi import Depends, HTTPException, status
from sqlalchemy.orm import Session

from app.core.db import get_db
from app.models import User

DEMO_USER_ID = 1


def get_current_user(db: Session = Depends(get_db)) -> User:
    # TODO: À implémenter par le développeur (SOB-030)
    # Lire le header "Authorization: Bearer <jwt>", vérifier la signature avec settings.jwt_secret,
    # charger l'utilisateur correspondant à "sub" et lever 401 si le jeton est absent ou invalide.
    user = db.get(User, DEMO_USER_ID)
    if user is None:
        raise HTTPException(status.HTTP_503_SERVICE_UNAVAILABLE, "Base vide : lancez `python -m app.seed`")
    return user
