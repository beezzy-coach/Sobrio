/** Histogramme minimaliste en CSS (24 barres). TODO: À implémenter par le développeur (SOB-010) — axe, infobulle. */
export default function HourlyBars({ values, unit }: { values: number[]; unit: string }) {
  const max = Math.max(...values, 1);
  return (
    <div>
      <div className="bars" aria-label={`Consommation par heure (${unit})`}>
        {values.map((v, h) => (
          <span key={h} style={{ height: `${(v / max) * 100}%` }} title={`${h} h : ${v} ${unit}`} />
        ))}
      </div>
      <div className="muted" style={{ display: "flex", justifyContent: "space-between", fontSize: 12 }}>
        <span>0 h</span>
        <span>12 h</span>
        <span>23 h</span>
      </div>
    </div>
  );
}
