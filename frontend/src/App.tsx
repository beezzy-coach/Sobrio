import { Route, Routes } from "react-router-dom";
import Header from "./components/Header";
import CarbonPage from "./pages/CarbonPage";
import DashboardPage from "./pages/DashboardPage";
import HomePage from "./pages/HomePage";
import MachinesPage from "./pages/MachinesPage";

export default function App() {
  return (
    <>
      <Header />
      <main className="container">
        <Routes>
          <Route path="/" element={<HomePage />} />
          <Route path="/tableau-de-bord" element={<DashboardPage />} />
          <Route path="/machines" element={<MachinesPage />} />
          <Route path="/carbone" element={<CarbonPage />} />
          {/* TODO: À implémenter par le développeur (SOB-001) — page 404 (path="*") */}
          {/* TODO: À implémenter par le développeur (SOB-005) — page détail /machines/:id */}
        </Routes>
      </main>
      <footer className="footer">
        <span>Sobrio · projet open source</span>
        <span>Données carbone : éco2mix (RTE)</span>
      </footer>
    </>
  );
}
