"""Test d'API avec le TestClient FastAPI. La base est remplacée par une fausse session."""

from fastapi.testclient import TestClient

from app.core.db import get_db
from app.main import app


class FakeSession:
    def __init__(self, fail: bool = False):
        self.fail = fail

    def execute(self, *_args, **_kwargs):
        if self.fail:
            raise RuntimeError("database down")


def _client(fail: bool) -> TestClient:
    app.dependency_overrides[get_db] = lambda: FakeSession(fail)
    return TestClient(app)


def test_health_ok():
    response = _client(fail=False).get("/health")
    assert response.status_code == 200
    assert response.json()["database"] == "up"


def test_health_degraded_when_database_is_down():
    response = _client(fail=True).get("/health")
    assert response.status_code == 503
    assert response.json()["status"] == "degraded"


def teardown_module():
    app.dependency_overrides.clear()
