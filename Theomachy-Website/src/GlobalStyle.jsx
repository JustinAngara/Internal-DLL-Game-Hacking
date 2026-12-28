import { createGlobalStyle } from 'styled-components';

const GlobalStyle = createGlobalStyle`
  :root {
    --ink: #0b0a0c;
    --ink-raised: #121115;
    --ink-sunken: #08070a;
    --ink-hover: #17151b;

    --paper: #ece6da;
    --paper-dim: #a39c90;
    --paper-faint: #6b665e;

    --bronze: #c79a57;
    --bronze-bright: #e3bd83;
    --bronze-dim: #8f6f3e;

    --attack: var(--bronze);
    --defense: #8aa6ad;
    --misc: #8f887c;

    --line: color-mix(in srgb, var(--paper) 12%, transparent);
    --line-strong: color-mix(in srgb, var(--paper) 22%, transparent);
    --line-faint: color-mix(in srgb, var(--paper) 7%, transparent);

    --font-display: 'Fraunces', 'Georgia', 'Times New Roman', serif;
    --font-sans: 'IBM Plex Sans', system-ui, -apple-system, 'Segoe UI', sans-serif;
    --font-mono: 'IBM Plex Mono', ui-monospace, 'SFMono-Regular', 'Consolas', monospace;

    --text-xs: 0.78rem;
    --text-sm: 0.9rem;
    --text-base: 1.0625rem;
    --text-md: clamp(1.15rem, 0.9rem + 0.9vw, 1.33rem);
    --text-lg: clamp(1.4rem, 1rem + 1.4vw, 1.9rem);
    --text-xl: clamp(1.9rem, 1.2rem + 2.6vw, 2.9rem);
    --text-2xl: clamp(2.5rem, 1.3rem + 4.6vw, 4.6rem);
    --text-3xl: clamp(3.2rem, 1.2rem + 8vw, 7rem);

    --leading-tight: 1.08;
    --leading-snug: 1.3;
    --leading-body: 1.62;

    --sp-1: 0.25rem;
    --sp-2: 0.5rem;
    --sp-3: 0.75rem;
    --sp-4: 1rem;
    --sp-5: 1.5rem;
    --sp-6: 2rem;
    --sp-7: 3rem;
    --sp-8: 4.5rem;
    --sp-9: 7rem;
    --sp-10: 10rem;

    --container: 74rem;
    --measure: 66ch;
    --gutter: clamp(1.25rem, 5vw, 4rem);
    --header-h: 4.5rem;

    --radius: 3px;
    --radius-lg: 5px;

    --ease: cubic-bezier(0.2, 0.6, 0.2, 1);
    --dur: 180ms;
    --dur-slow: 320ms;
  }

  *,
  *::before,
  *::after {
    box-sizing: border-box;
  }

  * {
    margin: 0;
  }

  html {
    -webkit-text-size-adjust: 100%;
    text-size-adjust: 100%;
  }

  body {
    min-height: 100vh;
    background-color: var(--ink);
    color: var(--paper);
    font-family: var(--font-sans);
    font-size: var(--text-base);
    line-height: var(--leading-body);
    font-weight: 400;
    letter-spacing: 0.01em;
    background-image: linear-gradient(180deg, #0d0c10 0%, var(--ink) 38%, var(--ink) 100%);
    background-attachment: fixed;
    -webkit-font-smoothing: antialiased;
    -moz-osx-font-smoothing: grayscale;
    text-rendering: optimizeLegibility;
  }

  img,
  picture,
  svg,
  video,
  canvas {
    display: block;
    max-width: 100%;
  }

  input,
  button,
  textarea,
  select {
    font: inherit;
    color: inherit;
  }

  button {
    background: none;
    border: none;
    cursor: pointer;
  }

  a {
    color: inherit;
    text-decoration: none;
  }

  ul,
  ol {
    list-style: none;
    padding: 0;
  }

  h1,
  h2,
  h3,
  h4 {
    font-weight: inherit;
    line-height: 1.1;
    text-wrap: balance;
  }

  p {
    text-wrap: pretty;
  }

  :focus-visible {
    outline: 2px solid var(--bronze);
    outline-offset: 3px;
  }

  ::selection {
    background: color-mix(in srgb, var(--bronze) 32%, transparent);
    color: var(--paper);
  }

  @media (prefers-reduced-motion: reduce) {
    *,
    *::before,
    *::after {
      animation-duration: 0.001ms !important;
      animation-iteration-count: 1 !important;
      transition-duration: 0.001ms !important;
      scroll-behavior: auto !important;
    }
  }
`;

export default GlobalStyle;
