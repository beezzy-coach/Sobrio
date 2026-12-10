import { useEffect, useState } from "react";
import HourlyBars from "../components/HourlyBars";
import MockDataNotice from "../components/MockDataNotice";
import { api } from "../lib/api";
import type { CarbonDay } from "../types/api";

export default function CarbonPage() {
  const [day, setDay] = useState<CarbonDay | null>(null);
  const [mock, setMock] = useState(false);

  useEffect(() => {
    api.carbonToday().then((r) => {
      setDay(r.data);
      setMock(r.mock || r.data.mock);
    });
  }, []);

  if (!day) return <p className="muted">Chargement…</p>;
  // Moyenne horaire à partir des points au quart d'heure
  const hourly = Array.from({ length: 24 }, (_, h) => {
    const pts = day.points.filter((p) => new Date(p.ts).getHours() === h);
    return pts.length ? Math.round(pts.reduce((a, p) => a + p.g_co2_per_kwh, 0) / pts.length) : 0;
  });

  return (
    <>
      <MockDataNotice visible={mock} />
      <h1>Électricité bas carbone</h1>
      <p className="muted">
        Intensité carbone de l'électricité française aujourd'hui, en grammes de CO2 par kWh. Plus la barre est basse, plus il
        est intéressant de lancer les tâches énergivores (fours, charges de batteries, compresseurs de stockage).
      </p>
      <section className="card">
        <h2>g CO2 / kWh par heure</h2>
        <HourlyBars values={hourly} unit="g/kWh" />
      </section>
      {/* TODO: À implémenter par le développeur (SOB-023) — encart « Meilleur créneau de 2 h » (API /api/carbon/best-window) */}
    </>
  );
}
