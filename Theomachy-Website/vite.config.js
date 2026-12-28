import { defineConfig } from 'vite';
import react from '@vitejs/plugin-react';

// Relative base so the built site can be served from any path (file host,
// subdirectory, etc.) without rewriting asset URLs.
export default defineConfig({
  base: './',
  plugins: [react()],
  server: {
    port: 5178,
  },
});
