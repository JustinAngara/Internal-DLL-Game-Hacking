
export const services = [
  {
    index: '01',
    slug: 'themis',
    group: 'cheat',
    name: 'Themis',
    domain: 'Server',
    role: 'Trust root & delivery authority',
    blurb: 'Authenticates clients, runs the session state machine, and releases the sealed build.',
    lead: 'The server every client must satisfy before anything is delivered.',
    summary:
      'Themis is the server-side trust root. It authenticates each client, runs a strictly server-authoritative session state machine, verifies attestation, and only then seals and delivers the build to that one session.',
    description: [
      'Every exchange is gated by Themis. It advances a fail-closed state machine and refuses to proceed the moment a check fails — there is no client-trusted path around it.',
      'Once a session reaches the attested state, Themis seals the payload with an authenticated-encryption envelope bound to that session and releases it. A replayed nonce or a bad authentication tag collapses the session instead of leaking data.',
    ],
    stateMachine: ['REGISTERED', 'AUTHED', 'ATTESTED', 'CONSUMED', 'CLOSED'],
    responsibilities: [
      'Client registration and identity binding',
      'Attestation verification before any release',
      'Server-authoritative session state machine',
      'AEAD-sealed, per-session build delivery',
    ],
    tech: ['C++17', 'cpp-httplib', 'libsodium', 'X25519 · XChaCha20-Poly1305 · Ed25519'],
    related: ['aegis', 'hermes'],
  },
  {
    index: '02',
    slug: 'aegis',
    group: 'cheat',
    name: 'Aegis',
    domain: 'Client',
    role: 'Client connector',
    blurb: 'The client that performs the handshake with Themis and relays the verified build inward.',
    lead: 'The only client that talks to the server, and the bridge to the local components.',
    summary:
      'Aegis is the client side of the protocol. It opens the session, performs the key exchange, and runs register → login → attest → fetch against Themis, then hands the verified build to the loader.',
    description: [
      'Aegis holds no standing trust of its own. It earns each step from the server and carries nothing further than it is granted.',
      'After Themis releases the sealed build, Aegis opens the envelope in memory and passes the bytes to Hermes. It is a separate executable from the loader so the network and crypto boundary stays distinct from in-process mapping.',
    ],
    responsibilities: [
      'Session handshake and X25519 key exchange',
      'Register / login / attest / fetch flow',
      'In-memory envelope open and verification',
      'Hand-off of the verified build to Hermes',
    ],
    tech: ['C++17', 'Winsock', 'libsodium'],
    related: ['themis', 'hermes', 'neoptolemus'],
  },
  {
    index: '03',
    slug: 'hermes',
    group: 'cheat',
    name: 'Hermes',
    domain: 'Client',
    role: 'Loader & manual mapper',
    blurb: 'Maps the verified module into the target process directly in memory, never via disk.',
    lead: 'Loads the delivered module into the target without writing a loadable image to disk.',
    summary:
      'Hermes is the client-side loader: a manual mapper that takes the verified bytes from Aegis and maps the core module into the target process in memory.',
    description: [
      'It resolves imports, applies relocations, and executes the module entry point by hand, so no loadable image is ever written to disk.',
      'It is built as a thin executable over a reusable loader library, so the mapping logic can be exercised directly by the test suite while the real binary still performs the end-to-end load.',
    ],
    responsibilities: [
      'In-memory (manual-map) loading of the core module',
      'Import resolution and relocation fix-ups',
      'Entry-point execution without an on-disk image',
      'Reusable loader library for testing',
    ],
    tech: ['C++17', 'Manual mapping', 'Windows PE'],
    related: ['aegis', 'neoptolemus'],
  },
  {
    index: '04',
    slug: 'neoptolemus',
    group: 'cheat',
    name: 'Neoptolemus',
    domain: 'Payload',
    role: 'Core module',
    blurb: 'The in-memory module Hermes maps — the feature subsystems, SDK, and obfuscation core.',
    lead: 'The module everything upstream exists to deliver and run.',
    summary:
      'Neoptolemus is the core module mapped into the target: the in-memory component that houses the feature subsystems, the SDK those features are built on, and the obfuscation engine that protects them.',
    description: [
      'Inside the target it runs as an in-memory module and exposes a small SDK — memory access, pattern scanning, logging, math and string helpers — that its feature subsystems are composed from.',
      'It also carries its own protective layer: a polymorphic engine and return-address spoofing live alongside the feature code, compiled as separable units so each can be exercised and reasoned about in isolation.',
    ],
    responsibilities: [
      'In-memory feature / hook subsystems',
      'Self-contained module SDK (memory, scan, logging)',
      'Polymorphic engine & return-address spoofing',
      'Separable units for isolated testing',
    ],
    tech: ['C++17', 'Function hooking', 'ImGui', 'MASM'],
    related: ['hermes', 'hygieia'],
  },
  {
    index: '05',
    slug: 'argus',
    group: 'anticheat',
    name: 'Argus',
    domain: 'Anti-Cheat',
    role: 'Detection',
    blurb: 'The anti-cheat counterpart the delivery system is designed and tested against.',
    lead: 'The detection side — the opponent the rest of the system is measured against.',
    summary:
      'Argus is the anti-cheat counterpart: integrity checking, process and thread inspection, environment and timing analysis, and the detection telemetry a monitor would gather.',
    description: [
      'Argus models the opposing force so the rest of the system can be reasoned about under a real opponent rather than an imagined one.',
      'Keeping both the attacker and the detector in one body of work is the point — they evolve against each other instead of being studied in isolation.',
    ],
    responsibilities: [
      'Internal integrity verification',
      'Process, thread and environment inspection',
      'Timing and debugger-presence analysis',
      'Detection telemetry and reporting',
    ],
    tech: ['C++17', 'Direct3D 11 · DXGI', 'Winsock'],
    related: ['hygieia', 'erebus'],
  },
  {
    index: '06',
    slug: 'hygieia',
    group: 'misc',
    name: 'Hygieia',
    domain: 'Tooling',
    role: 'Test harness',
    blurb: 'SDET harness that drives the real compiled binaries through unit and end-to-end cases.',
    lead: 'Drives the actual compiled artifacts and reports what really holds.',
    summary:
      'Hygieia is the SDET harness. It drives the actual compiled artifacts through unit and real-binary end-to-end cases, so results are measured against the real binaries rather than stand-ins.',
    description: [
      'Rather than fake behaviour with in-process stand-ins, Hygieia launches the real executables and exercises the real module, tearing down what it spawns afterward. Every case is written as a specification — name, intent, numbered steps, and an expected result — so a run reads as a report, not a stack trace.',
      'It is a single harness, not a scatter of test apps: orchestration lives in reusable steps that handlers compose, which keeps coverage broad and the suite itself maintainable.',
    ],
    responsibilities: [
      'Real-binary end-to-end test cases',
      'Unit checks of the module SDK and obfuscation',
      'Reusable, composable test steps',
      'Human-readable specs and reports',
    ],
    tech: ['C++17', 'Console TUI', 'Headless CI mode'],
    related: ['neoptolemus', 'argus'],
  },
  {
    index: '07',
    slug: 'erebus',
    group: 'misc',
    name: 'Erebus',
    domain: 'Kernel',
    role: 'Kernel driver',
    blurb: 'Windows kernel-mode driver exposing a device to the user-mode components.',
    lead: 'The kernel-mode driver for operations that cannot run in user space.',
    summary:
      'Erebus is a Windows kernel-mode driver. It registers a device and symbolic link and answers a defined request interface from the user-mode components above it.',
    description: [
      'Where the other components run in user space, Erebus operates below it. It registers a device and a symbolic link and services a defined request (IOCTL) interface — the controlled crossing between user mode and kernel mode.',
      'Because it runs in the most sensitive part of the system, it is developed under test-signing against a dedicated debug target, with a kernel debugger attached across the whole bring-up.',
    ],
    responsibilities: [
      'Kernel-mode device and symbolic link',
      'Defined request (IOCTL) interface to user space',
      'Test-signed development and loading',
      'Kernel-debugger-assisted bring-up',
    ],
    tech: ['C', 'WDM / kernel', 'WinDbg'],
    related: ['argus'],
  },
];

export const serviceBySlug = (slug) => services.find((s) => s.slug === slug);

export const pipeline = ['themis', 'aegis', 'hermes', 'neoptolemus'];
