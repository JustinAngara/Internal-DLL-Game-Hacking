# Theomachy — Website

Informational site for the Theomachy service pantheon (Themis, Aegis, Hermes,
Neoptolemus, Argus, Hygieia, Erebus).

Static **React + Vite** site. No inline CSS — all styling lives under
[`src/styles/`](src/styles) as global stylesheets plus CSS Modules.

## Develop

```bash
npm install
npm run dev        # http://localhost:5178
```

## Build

```bash
npm run build      # outputs to dist/
npm run preview    # serve the production build locally
```

The build uses a relative base (`base: './'` in `vite.config.js`) and a
`HashRouter`, so the `dist/` output can be served from any static host or
subdirectory without server-side route rewriting.

## Structure

```
index.html              # entry, font links
src/
  main.jsx              # React root; imports the three global stylesheets
  App.jsx               # routes
  data/services.js      # single source of truth for the 7 services
  components/           # Header, Footer, Layout, RegisterRow, Pipeline, …
  pages/                # Home, Services, ServiceDetail, Architecture, About, 404
  styles/
    reset.css           # global: reset
    tokens.css          # global: design tokens (color, type, spacing)
    global.css          # global: base element styling
    components/*.module.css
    pages/*.module.css
```

## Design

Editorial "classical codex" direction: near-black warm ink, a single bronze
accent, and a deliberate type trio — **Fraunces** (display), **IBM Plex Sans**
(body), **IBM Plex Mono** (labels). Adding a service is a single entry in
`src/data/services.js`; every page, the register, and the pipeline update from it.
