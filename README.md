# 🔌 Sobrio

> Une **supervision énergétique open source** pour les ateliers industriels : Sobrio mesure ce que consomme chaque machine, repère les gaspillages (machines oubliées la nuit, compresseurs qui fuient, veilles interminables) et indique les heures où l'électricité française est la moins carbonée.

**Sobrio est un projet open source** développé ticket après ticket, avec une revue de code systématique.

Le squelette fonctionne déjà de bout en bout (simulateur d'usine → MQTT → ingestion → base → API → interface), avec en option une chaîne industrielle en C/C++ (compteur Modbus → passerelle → MQTT) et un capteur ESP32. Les fonctionnalités manquantes sont marquées dans le code par :

```python
# TODO: À implémenter par le développeur (SOB-0XX)
```

… et chaque `SOB-0XX` correspond à une User Story détaillée dans le [backlog du wiki](https://github.com/beezzy-coach/Sobrio/wiki/Backlog) et à une **issue GitHub** suivie sur le **kanban du projet**.

> 💡 **Pas besoin de matériel.** Un simulateur d'usine publie en continu la puissance de 8 machines (compresseur, four, centres d'usinage, presse…), et le seed injecte 14 jours d'historique **factice**. Les tickets « iot & industrie » et « embarqué » vous apprennent ensuite à brancher de vrais protocoles (Modbus, OPC UA) et un vrai capteur.

---

## 🧱 Stack

| Couche | Techno |
|---|---|
| Frontend | React 18, TypeScript, Vite, React Router |
| Backend | Python 3.12, FastAPI, Pydantic v2 |
| Base de données | PostgreSQL 16 + TimescaleDB (séries temporelles), SQLAlchemy 2, Alembic |
| IoT | MQTT (broker Mosquitto, client paho-mqtt), simulateur d'usine ; OPC UA à venir |
| Passerelle industrielle | C++17, CMake : lecture des compteurs en Modbus TCP, publication MQTT (protocoles codés sans dépendance) ; compteur Modbus simulé |
| Capteur embarqué | C, ESP32 (ESP-IDF 5.1+) avec pince ampèremétrique ; mode simulé sur PC |
| Tests | pytest (+ doctests), TestClient FastAPI |
| Infra locale | Docker Compose |
| Source de données | [éco2mix — RTE](https://odre.opendatasoft.com/explore/dataset/eco2mix-national-tr/) (intensité carbone de l'électricité, open data) |

## 🚀 Démarrage rapide

**Prérequis :** [Docker Desktop](https://www.docker.com/products/docker-desktop/) et Git. C'est tout.

```bash
git clone https://github.com/beezzy-coach/Sobrio.git
cd Sobrio
cp .env.example .env
docker compose up --build
```

Puis ouvrir :

| Service | URL |
|---|---|
| 🖥️ Application | http://localhost:5173 |
| 📘 API — doc interactive (Swagger) | http://localhost:8000/docs |
| 🔌 API — santé | http://localhost:8000/health |
| ⚡ API — bilan du jour | http://localhost:8000/api/energy/summary |
| 📡 Broker MQTT | `localhost:1883`, topic `sobrio/#` (avec [MQTT Explorer](https://mqtt-explorer.com/) par exemple) |
| 🗄️ Adminer (UI SQL) | http://localhost:8080 — système *PostgreSQL*, serveur `db`, utilisateur/mot de passe/base `sobrio` |

Au démarrage, le backend applique les migrations et injecte les **données de démo** : l'atelier fictif de *Nadia*, responsable énergie (`demo@sobrio.dev`), avec 3 ateliers, 8 machines et 14 jours de mesures toutes les 5 minutes. Le simulateur publie ensuite une nouvelle mesure par machine toutes les 5 secondes.

### Sans Docker (optionnel)

```bash
# Terminal 1 — base de données et broker MQTT
docker compose up db mqtt

# Terminal 2 — API
cd backend
python -m venv .venv && source .venv/bin/activate   # Windows : .venv\Scripts\activate
pip install -r requirements-dev.txt
alembic upgrade head && python -m app.seed
uvicorn app.main:app --reload

# Terminaux 3 et 4 — simulateur et ingestion
python -m app.simulator
python -m app.ingest

# Terminal 5 — frontend
cd frontend
npm install
npm run dev
```

> 💡 Si l'API n'est pas joignable, le frontend affiche des **données factices** (avec un bandeau d'avertissement) : vous pouvez travailler sur l'UI seule.

### Commandes utiles

```bash
cd backend && pytest                    # tests (dont les doctests de app/services)
cd backend && ruff check . && mypy app  # lint + typage
cd backend && alembic revision --autogenerate -m "..."   # nouvelle migration
cd frontend && npm run build            # build de production du front
docker compose logs -f simulator ingestor   # voir passer les mesures
SIMULATOR_SKIP=CMP-01,CTA-01,ECL-01 docker compose --profile passerelle up --build   # avec la passerelle C++
docker compose down -v                  # tout arrêter ET effacer la base
```

### Passerelle (C++) et capteur (C)

Il faut un compilateur C/C++ et CMake (Linux, macOS ou WSL) ; aucune bibliothèque externe.

```bash
# Passerelle Modbus TCP → MQTT et compteur simulé
cmake -S gateway -B gateway/build && cmake --build gateway/build -j
ctest --test-dir gateway/build --output-on-failure
./gateway/build/compteur-simule &                         # compteur Modbus TCP sur le port 5020
REGISTERS_FILE=gateway/registres.conf ./gateway/build/sobrio-gateway

# Capteur : mode simulé et tests sur PC (pas besoin de carte)
cmake -S firmware/host -B firmware/build-host && cmake --build firmware/build-host
ctest --test-dir firmware/build-host --output-on-failure
./firmware/build-host/capteur-simule USI TOUR-01 25

# Capteur sur une vraie carte ESP32 (ESP-IDF 5.1 ou plus installé)
cd firmware && idf.py set-target esp32 && idf.py build flash monitor
```

## 📚 Documentation

Toute la documentation du projet vit dans le **[wiki](https://github.com/beezzy-coach/Sobrio/wiki)**. Chaque membre de l'équipe peut la compléter et la corriger directement, sans passer par une Pull Request (règles dans [CONTRIBUTING.md](CONTRIBUTING.md#documentation-wiki)).

| Page du wiki | Contenu |
|---|---|
| [Cahier des charges](https://github.com/beezzy-coach/Sobrio/wiki/Cahier-des-charges) | Personas, règles métier, périmètre, glossaire |
| [Architecture technique](https://github.com/beezzy-coach/Sobrio/wiki/Architecture) | Modèle de données, flux MQTT, API, arborescence |
| [Maquettes](https://github.com/beezzy-coach/Sobrio/wiki/Maquettes) | Maquettes texte des écrans |
| [Backlog](https://github.com/beezzy-coach/Sobrio/wiki/Backlog) | User Stories classées par difficulté |
| [Simulateur et protocoles industriels](https://github.com/beezzy-coach/Sobrio/wiki/Simulateur-et-protocoles) | Profils de machines, topics MQTT, Modbus et OPC UA — **à lire avant tout ticket IoT** |
| [Passerelle et capteur (C/C++)](https://github.com/beezzy-coach/Sobrio/wiki/Passerelle-et-capteur) | Passerelle Modbus → MQTT, compteur simulé, capteur ESP32 — **à lire avant tout ticket embarqué** || [Contribuer](CONTRIBUTING.md) | Prendre un ticket, workflow Git, revue de code, documentation |

## ✅ Avancement

L'état des fonctionnalités (fait / à faire) est tenu à jour sur la [page d'accueil du wiki](https://github.com/beezzy-coach/Sobrio/wiki), et le détail ticket par ticket dans les [issues](https://github.com/beezzy-coach/Sobrio/issues).

## 💬 Communication

L'équipe échange dans **[Discussions](https://github.com/beezzy-coach/Sobrio/discussions)** (annonces, questions techniques, entraide, idées, points hebdo, sondages). Présentez-vous dans le message de bienvenue épinglé ! Les règles d'usage sont dans [CONTRIBUTING.md](CONTRIBUTING.md).

## 🤝 Contribuer

Lisez [CONTRIBUTING.md](CONTRIBUTING.md), choisissez un ticket 🟢 dans la colonne **À faire** du kanban et lancez-vous !

## 📄 Licence

MIT.
