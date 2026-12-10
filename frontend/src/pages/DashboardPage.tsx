import { useEffect, useState } from "react";
import HourlyBars from "../components/HourlyBars";
import MockDataNotice from "../components/MockDataNotice";
import StatTile from "../components/StatTile";
import { api } from "../lib/api";
import type { EnergySummary, MachineLive } from "../types/api";

export default function DashboardPage() {
  const [summary, setSummary] = useState<EnergySummary | null>(null);
  const [machines, setMachines] = useState<MachineLive[]>([]);
  const [mock, setMock] = useState(false);

  useEffect(() => {
    api.summary().then((r) => {
      setSummary(r.data);
      setMock((m) => m || r.mock);
    });
    api.machines().then((r) => {
      setMachines(r.data);
      setMock((m) => m || r.mock);
    });
    // TODO: À implémenter par le développeur (SOB-011) — rafraîchir toutes les 30 s
  }, []);

  if (!summary) return <p className="muted">Chargement…</p>;
  const running = machines.filter((m) => m.state === "running").length;
  const idle = machines.filter((m) => m.state === "idle").length;

  return (
    <>
      <MockDataNotice visible={mock} />
      <div className="page-title">
        <h1>Atelier de démo — {new Date(summary.day).toLocaleDateString("fr-FR")}</h1>
        {/* TODO: À implémenter par le développeur (SOB-003) — sélecteur de jour */}
      </div>
      <div className="tiles">
        <StatTile label="Consommation du jour" value={`${summary.total_kwh} kWh`} />
        <StatTile label="Hors horaires d'ouverture" value={summary.off_hours_kwh ?? "—"} hint="SOB-012" />
        <StatTile label="CO2 émis" value={summary.co2_kg ?? "—"} hint="SOB-021" />
        <StatTile label="Machines" value={`${running} en prod.`} hint={`${idle} à vide`} />
      </div>
      <section className="card">
        <h2>Consommation par heure (kWh)</h2>
        <HourlyBars values={summary.hourly_kwh} unit="kWh" />
      </section>
      <section className="card">
        <h2>Par machine</h2>
        <table className="table">
          <thead>
            <tr>
              <th>Machine</th>
              <th>Énergie (kWh)</th>
              <th>Dont à vide</th>
            </tr>
          </thead>
          <tbody>
            {summary.machines.map((m) => (
              <tr key={m.machine_id}>
                <td>{m.name}</td>
                <td>{m.energy_kwh}</td>
                <td>{m.idle_kwh ?? "—"}</td>
              </tr>
            ))}
          </tbody>
        </table>
      </section>
    </>
  );
}
