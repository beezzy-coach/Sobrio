import type { CarbonDay, EnergySummary, MachineLive } from "../types/api";

const M: [string, string, string, number, number, number][] = [
  ["CMP-01", "Compresseur à vis 37 kW", "compressor", 37, 9, 27.4],
  ["FOUR-01", "Four de revenu", "oven", 60, 12, 54.1],
  ["CNC-01", "Centre d'usinage DMG 1", "cnc", 25, 4, 19.8],
  ["CNC-02", "Centre d'usinage DMG 2", "cnc", 25, 4, 4.3],
  ["TOUR-01", "Tour CN", "cnc", 15, 2.5, 0.2],
  ["PRS-01", "Presse hydraulique 200 t", "press", 45, 6, 13.6],
  ["CTA-01", "Centrale de traitement d'air", "hvac", 18, 5, 10.9],
  ["ECL-01", "Éclairage de l'atelier", "lighting", 6, 0.6, 6.0],
];

function state(p: number, nominal: number, idle: number): MachineLive["state"] {
  if (p < 0.05 * nominal) return "off";
  if (p <= 1.3 * idle) return "idle";
  return "running";
}

export const mockMachines: MachineLive[] = M.map(([code, name, kind, nominal, idle, p], i) => ({
  id: i + 1, code, name, kind, workshop_id: 1, nominal_kw: nominal, idle_kw: idle,
  last_power_kw: p, last_seen: new Date().toISOString(), state: state(p, nominal, idle),
}));

export function mockSummary(): EnergySummary {
  const hourly = Array.from({ length: 24 }, (_, h) => (h >= 6 && h < 21 ? 120 + 25 * Math.sin(h) : 38));
  const machines = M.map(([code, name], i) => ({
    machine_id: i + 1, code, name, energy_kwh: Math.round((hourly.reduce((a, b) => a + b) / 8) * (1 + i / 10)), idle_kwh: null,
  }));
  return {
    day: new Date().toISOString().slice(0, 10),
    total_kwh: Math.round(hourly.reduce((a, b) => a + b)),
    off_hours_kwh: null,
    co2_kg: null,
    hourly_kwh: hourly.map((x) => Math.round(x * 10) / 10),
    machines,
  };
}

export function mockCarbon(): CarbonDay {
  const start = new Date();
  start.setUTCHours(0, 0, 0, 0);
  return {
    mock: true,
    points: Array.from({ length: 96 }, (_, i) => {
      const h = i / 4;
      const v = 32 + 18 * Math.exp(-((h - 8.5) ** 2) / 4) + 26 * Math.exp(-((h - 19) ** 2) / 3);
      return { ts: new Date(start.getTime() + i * 900_000).toISOString(), g_co2_per_kwh: Math.round(v * 10) / 10 };
    }),
  };
}
