      import { NavLink } from "react-router-dom";

      const LINKS = [
        { to: "/tableau-de-bord", label: "Tableau de bord" },
{ to: "/machines", label: "Machines" },
{ to: "/carbone", label: "Électricité bas carbone" },
      ];

      export default function Header() {
        // TODO: À implémenter par le développeur (SOB-009) — menu burger en dessous de 640 px
        return (
          <header className="header">
            <NavLink to="/" className="logo">
              🔌 Sobrio
            </NavLink>
            <nav>
              {LINKS.map((l) => (
                <NavLink key={l.to} to={l.to} className={({ isActive }) => (isActive ? "nav-link active" : "nav-link")}>
                  {l.label}
                </NavLink>
              ))}
            </nav>
          </header>
        );
      }
