import { useEffect, useState } from "react";
import MockDataNotice from "../components/MockDataNotice";
import StateBadge from "../components/StateBadge";
import { api } from "../lib/api";
import type { MachineLive } from "../types/api";

export default function MachinesPage() {
  const [machines, setMachines] = useState<MachineLive[] | null>(null);
  const [mock, setMock] = useState(false);

  useEffect(() => {
    api.machines().then((r) => {
      setMachines(r.data);
      setMock(r.mock);
    });
  }, []);

  if (!machines) return <p className="muted">Chargement…</p>;
  return (
    <>
      <MockDataNotice visible={mock} />
      <h1>Machines</h1>
      {/* TODO: À implémenter par le développeur (SOB-002) — filtre par atelier et par état */}
      <table className="table">
        <thead>
          <tr>
            <th>Code</th>
            <th>Machine</th>
            <th>Puissance actuelle</th>
            <th>Nominale</th>
            <th>État</th>
          </tr>
        </thead>
        <tbody>
          {machines.map((m) => (
            <tr key={m.id}>
              <td>
                <code>{m.code}</code>
              </td>
              <td>{m.name}</td>
              <td>{m.last_power_kw ?? "—"} kW</td>
              <td>{m.nominal_kw} kW</td>
              <td>
                <StateBadge state={m.state} />
              </td>
            </tr>
          ))}
        </tbody>
      </table>
    </>
  );
}
