import { Link } from "react-router-dom";

const STEPS = [
  { icon: "🔌", title: "Mesurez chaque machine", text: "Compteurs ou automates remontent la puissance en continu (MQTT, Modbus, OPC UA)." },
  { icon: "🕵️", title: "Traquez le gaspillage", text: "Machines oubliées la nuit, compresseurs qui fuient, veilles interminables : Sobrio les repère." },
  { icon: "🌱", title: "Produisez quand c'est bas carbone", text: "Décalez les tâches énergivores aux heures où l'électricité française émet le moins." },
];

export default function HomePage() {
  return (
    <section className="hero">
      <h1>
        L'énergie de l'atelier, <span className="accent">machine par machine</span>.
      </h1>
      <p className="lead">
        Sobrio aide les PME industrielles à comprendre ce que consomme chaque équipement, à supprimer les gaspillages et à
        produire aux heures où l'électricité est la plus propre.
      </p>
      <Link to="/tableau-de-bord" className="button">
        Voir l'atelier de démo
      </Link>
      <div className="steps">
        {STEPS.map((s) => (
          <article key={s.title} className="card">
            <span className="step-icon">{s.icon}</span>
            <h2>{s.title}</h2>
            <p>{s.text}</p>
          </article>
        ))}
      </div>
    </section>
  );
}
