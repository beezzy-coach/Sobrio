"""Schéma initial : utilisateurs, ateliers, machines, mesures.

Revision ID: 0001
Revises:
Create Date: 2026-12-10
"""
import sqlalchemy as sa

from alembic import op

revision = "0001"
down_revision = None
branch_labels = None
depends_on = None


def upgrade() -> None:
    op.create_table(
        "users",
        sa.Column("id", sa.Integer, primary_key=True),
        sa.Column("email", sa.String(255), nullable=False, unique=True),
        sa.Column("first_name", sa.String(100), nullable=False),
    )
    op.create_table(
        "workshops",
        sa.Column("id", sa.Integer, primary_key=True),
        sa.Column("code", sa.String(30), nullable=False, unique=True),
        sa.Column("name", sa.String(120), nullable=False),
        sa.Column("opening_hour", sa.Integer, nullable=False, server_default="6"),
        sa.Column("closing_hour", sa.Integer, nullable=False, server_default="21"),
        sa.Column("works_on_saturday", sa.Boolean, nullable=False, server_default=sa.false()),
    )
    op.create_table(
        "machines",
        sa.Column("id", sa.Integer, primary_key=True),
        sa.Column("code", sa.String(30), nullable=False, unique=True),
        sa.Column("name", sa.String(120), nullable=False),
        sa.Column("kind", sa.String(20), nullable=False),
        sa.Column("workshop_id", sa.Integer, sa.ForeignKey("workshops.id"), nullable=False),
        sa.Column("nominal_kw", sa.Float, nullable=False),
        sa.Column("idle_kw", sa.Float, nullable=False),
    )
    op.create_table(
        "measurements",
        sa.Column("id", sa.BigInteger, primary_key=True),
        sa.Column("machine_id", sa.Integer, sa.ForeignKey("machines.id", ondelete="CASCADE"), nullable=False),
        sa.Column("ts", sa.DateTime(timezone=True), nullable=False),
        sa.Column("power_kw", sa.Float, nullable=False),
    )
    op.create_index("ix_measurements_machine_ts", "measurements", ["machine_id", "ts"])


def downgrade() -> None:
    op.drop_table("measurements")
    op.drop_table("machines")
    op.drop_table("workshops")
    op.drop_table("users")
