"""Modèle de données (voir le wiki, page Architecture §2).

Toutes les puissances sont en kW, les énergies en kWh et les dates en UTC (règle R-01).
"""

from __future__ import annotations

import enum
from datetime import datetime

from sqlalchemy import BigInteger, DateTime, Enum, Float, ForeignKey, Index, String
from sqlalchemy.orm import Mapped, mapped_column, relationship

from app.core.db import Base


class MachineKind(enum.StrEnum):
    COMPRESSOR = "compressor"   # compresseur d'air : fuites = consommation la nuit
    OVEN = "oven"               # four de traitement thermique : longue montée en température
    CNC = "cnc"                 # centre d'usinage : cycles courts, veille fréquente
    PRESS = "press"             # presse hydraulique : pics de puissance
    HVAC = "hvac"               # chauffage / ventilation de l'atelier
    LIGHTING = "lighting"       # éclairage


class User(Base):
    __tablename__ = "users"

    id: Mapped[int] = mapped_column(primary_key=True)
    email: Mapped[str] = mapped_column(String(255), unique=True)
    first_name: Mapped[str] = mapped_column(String(100))
    # TODO: À implémenter par le développeur (SOB-030) — password_hash, rôle (responsable / technicien)


class Workshop(Base):
    """Un atelier (ou une ligne de production) qui regroupe des machines."""

    __tablename__ = "workshops"

    id: Mapped[int] = mapped_column(primary_key=True)
    code: Mapped[str] = mapped_column(String(30), unique=True)
    name: Mapped[str] = mapped_column(String(120))
    # Horaires d'ouverture : en dehors, toute consommation au-delà du talon est suspecte (R-03)
    opening_hour: Mapped[int] = mapped_column(default=6)
    closing_hour: Mapped[int] = mapped_column(default=21)
    works_on_saturday: Mapped[bool] = mapped_column(default=False)

    machines: Mapped[list[Machine]] = relationship(back_populates="workshop")


class Machine(Base):
    __tablename__ = "machines"

    id: Mapped[int] = mapped_column(primary_key=True)
    code: Mapped[str] = mapped_column(String(30), unique=True)  # sert aussi dans le topic MQTT
    name: Mapped[str] = mapped_column(String(120))
    kind: Mapped[MachineKind] = mapped_column(Enum(MachineKind, native_enum=False, length=20))
    workshop_id: Mapped[int] = mapped_column(ForeignKey("workshops.id"))
    nominal_kw: Mapped[float] = mapped_column(Float)   # puissance en production
    idle_kw: Mapped[float] = mapped_column(Float)      # puissance « allumée mais à l'arrêt »

    workshop: Mapped[Workshop] = relationship(back_populates="machines")


class Measurement(Base):
    """Une mesure de puissance instantanée.

    TODO: À implémenter par le développeur (SOB-017) — transformer la table en hypertable TimescaleDB
    et ajouter un agrégat continu horaire.
    """

    __tablename__ = "measurements"
    __table_args__ = (Index("ix_measurements_machine_ts", "machine_id", "ts"),)

    id: Mapped[int] = mapped_column(BigInteger, primary_key=True)
    machine_id: Mapped[int] = mapped_column(ForeignKey("machines.id", ondelete="CASCADE"))
    ts: Mapped[datetime] = mapped_column(DateTime(timezone=True))
    power_kw: Mapped[float] = mapped_column(Float)
