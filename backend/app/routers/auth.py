from fastapi import APIRouter, HTTPException

router = APIRouter()

# TODO: À implémenter par le développeur (SOB-030)
#   POST /api/auth/login     { email, password }  -> { access_token, token_type: "bearer" }
#   GET  /api/auth/me                             -> utilisateur courant
# Mot de passe haché avec bcrypt, JWT signé avec settings.jwt_secret.
# Deux rôles : « responsable » (tout voir, régler les seuils) et « technicien » (lecture + acquitter les alertes).


@router.post("/login", status_code=501)
def login():
    raise HTTPException(status_code=501, detail="Pas encore implémenté (SOB-030)")
