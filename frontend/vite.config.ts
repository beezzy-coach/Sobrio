import { defineConfig } from "vite";
import react from "@vitejs/plugin-react";

export default defineConfig({
  // Sous-chemin de publication (ex. /Sobrio/ sur GitHub Pages) ; « / » en local
  base: process.env.BASE_PATH ?? "/",
  plugins: [react()],
  server: {
    port: 5173,
    // Nécessaire pour le hot-reload dans Docker sur Windows/macOS
    watch: { usePolling: true },
  },
});
