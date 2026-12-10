interface Props {
  label: string;
  value: string | number;
  hint?: string;
}

export default function StatTile({ label, value, hint }: Props) {
  return (
    <div className="tile">
      <span className="tile-label">{label}</span>
      <strong className="tile-value">{value}</strong>
      {hint && <span className="tile-hint">{hint}</span>}
    </div>
  );
}
