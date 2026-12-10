import type { CarbonDay, EnergySummary, MachineLive } from "../types/api";
import { withFallback } from "./http";
import { mockCarbon, mockMachines, mockSummary } from "./mockData";

export const api = {
  machines: () => withFallback<MachineLive[]>("/api/machines", () => mockMachines),
  summary: (day?: string) => withFallback<EnergySummary>(`/api/energy/summary${day ? `?day=${day}` : ""}`, mockSummary),
  carbonToday: () => withFallback<CarbonDay>("/api/carbon/today", mockCarbon),
};
