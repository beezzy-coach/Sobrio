/** Accès à l'API, avec repli sur des données factices si l'API ne répond pas. */

const API_URL = import.meta.env.VITE_API_URL ?? "http://localhost:8000";

/** Version de démonstration en ligne (GitHub Pages) : pas d'API, uniquement des données factices. */
export const DEMO = import.meta.env.VITE_DEMO === "true";

export interface ApiResult<T> {
  data: T;
  /** true si l'API n'a pas répondu et que l'on affiche des données factices */
  mock: boolean;
}

export async function get<T>(path: string): Promise<T> {
  if (DEMO) throw new Error("Version de démonstration : pas d'API");
  // TODO: À implémenter par le développeur (SOB-031) — ajouter le header Authorization: Bearer <jwt>
  const res = await fetch(`${API_URL}${path}`);
  if (!res.ok) throw new Error(`${res.status} ${res.statusText}`);
  return res.json() as Promise<T>;
}

export async function send<T>(method: "POST" | "PUT" | "PATCH" | "DELETE", path: string, body?: unknown): Promise<T> {
  if (DEMO) throw new Error("Version de démonstration : pas d'API");
  const res = await fetch(`${API_URL}${path}`, {
    method,
    headers: { "Content-Type": "application/json" },
    body: body === undefined ? undefined : JSON.stringify(body),
  });
  if (!res.ok) throw new Error(`${res.status} ${res.statusText}`);
  return res.json() as Promise<T>;
}

/** Appelle l'API ; en cas d'échec réseau, renvoie les données factices pour pouvoir travailler sur l'UI seule. */
export async function withFallback<T>(path: string, fallback: () => T): Promise<ApiResult<T>> {
  try {
    return { data: await get<T>(path), mock: false };
  } catch {
    return { data: fallback(), mock: true };
  }
}

export { API_URL };
