import { DEMO } from "../lib/http";

export default function MockDataNotice({ visible }: { visible: boolean }) {
  if (!visible) return null;
  if (DEMO)
    return (
      <div className="notice" role="status">
        ℹ️ Version de démonstration en ligne : les données affichées sont fictives.
      </div>
    );
  return (
    <div className="notice" role="status">
      ⚠️ API injoignable : données factices affichées. Lancez <code>docker compose up</code> pour les vraies données de démo.
    </div>
  );
}
