import type { MachineState } from "../types/api";

const LABELS: Record<MachineState, [string, string]> = {
  running: ["En production", "badge-ok"],
  idle: ["À vide", "badge-warn"],
  off: ["À l'arrêt", "badge-muted"],
  unknown: ["Pas de mesure", "badge-danger"],
};

export default function StateBadge({ state }: { state: MachineState }) {
  const [label, cls] = LABELS[state];
  return <span className={`badge ${cls}`}>{label}</span>;
}
