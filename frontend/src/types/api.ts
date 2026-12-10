export type MachineState = "off" | "idle" | "running" | "unknown";

export interface MachineLive {
  id: number;
  code: string;
  name: string;
  kind: string;
  workshop_id: number;
  nominal_kw: number;
  idle_kw: number;
  last_power_kw: number | null;
  last_seen: string | null;
  state: MachineState;
}

export interface MachineEnergy {
  machine_id: number;
  code: string;
  name: string;
  energy_kwh: number;
  idle_kwh: number | null;
}

export interface EnergySummary {
  day: string;
  total_kwh: number;
  off_hours_kwh: number | null;
  co2_kg: number | null;
  hourly_kwh: number[];
  machines: MachineEnergy[];
}

export interface CarbonDay {
  mock: boolean;
  points: { ts: string; g_co2_per_kwh: number }[];
}
