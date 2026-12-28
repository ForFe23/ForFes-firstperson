# ForFes-firstperson — Resident v2.1

**Just first person. Nothing else.** A standalone camera-only ELF payload for GTA VI on a compatible jailbroken PS5. Load once per console session; it waits for the game and reapplies after the game is closed and reopened.

[**Download the tested ELF — v2.1**](https://github.com/ForFe23/ForFes-firstperson/releases/tag/v2.1) · [SHA-256](SHA256SUMS.txt) · [Source](src/) · [Tests](tests/)

## Compatibility

| Target | Confirmed configuration |
|---|---|
| Console | PS5 Slim (CFI-2115) |
| Firmware | 14.40 |
| Game | GTA VI, PPSA01547 |
| Build | 01.003.001 |
| Mode | Offline story mode |

Other firmware, title IDs and game builds are not supported by this release. The maintainer confirmed the supplied v2.1 ELF on this console, including reopening the game. Hardware testing is not a guarantee for other installations.

## Quick start

1. With your compatible homebrew environment and ELF loader already running, download the ELF from Releases.
2. Send it once through your existing loader (usually port 9021) or PS5-Tools. It can be loaded before opening GTA VI.
3. Wait for the native PS5 notification **Monitor listo. Abre GTA VI cuando quieras.** Open the game and enter story mode.
4. Wait for the applied notification. Press **R3 + D-pad Right** on foot to toggle first person.
5. Close and reopen GTA VI normally: the resident monitor detects the new game process and reapplies automatically. Reload the ELF after a console reboot or if the monitor was stopped.

Use only this camera patch: do not load v2.0 or another first-person patch at the same time. Test manually before enabling your existing autoloader. This payload does not install its own autoloader or unlock FPS, change FOV, modify weather, or add a mod menu.

## Safety and controls

- Checks firmware, title ID, three build signatures and both camera patch sites before changing memory.
- Waits for three consecutive stable player observations; this is a readiness heuristic, not an independent story-mode detector.
- Applies only once per process identity (PID and start time); stops on write failures and refuses unexpected bytes.
- A loopback lock prevents duplicate instances of this adaptation. It cannot detect every other payload.
- Backup your saves first. Use at your own risk, offline story mode only. A memory patch can still crash the game.

Files in `/data/firstperson-01547/`:

| File | Purpose |
|---|---|
| `log.txt` | Session and patch status; overwritten when the monitor starts. |
| `check.txt` | Create empty before loading for read-only diagnostic mode. Remove and reload to enable application. |
| `stop.txt` | Create empty to stop the resident monitor. Remove before loading again. |

Stopping the monitor does not undo an already-applied patch. Closing the game clears that process's in-memory patch.

## Build from source

Requires Docker with Linux amd64 support and access to the upstream SDK. From the repository root:

```bash
bash BUILD.command
```

Output: `src/ForFes-firstperson_14.40_PPSA01547_01.003.001_v2.1.elf`.

The Dockerfile uses the upstream PS5 Payload SDK v0.50 archive with SHA-256 verification and the pinned CRT commit for FW 14.40. The published ELF is the maintainer-supplied tested binary, not a new automated build; bit-for-bit rebuild equivalence has not been independently established.

## Tests

```bash
bash tests/run.sh
```

41 host-side mock checks: camera validation, notifications, game readiness and resident process lifecycle. See [test results](tests/results.txt). These do not emulate PS5 hardware or replace the maintainer's console test.

## Credits and notices

This is a single-feature adaptation of **[Leonida Enhanced Edition 3.1.0](https://github.com/lowbit/leonida-enhanced-edition)** by lowbit and contributors, with the original camera patch credited to **[ZiZc3 / VI-Patch](https://github.com/ZiZc3/VI-Patch)**. A special thanks to both projects and [PS5 Payload SDK](https://github.com/ps5-payload-dev/sdk) contributors. ForFes maintains the standalone adaptation and resident lifecycle; original work remains credited to its authors.

See [upstream notices](UPSTREAM_NOTICES.md), preserved from the upstream package, and [SDK GPL-3.0 text](SDK-GPL-3.0.txt). Upstream notices describe the full original project; unrelated features are not bundled here. The original project archive does not contain a blanket project license; no claim of ownership or blanket relicensing of third-party code is made. Redistribution authorization was confirmed by the maintainer. Applicable upstream terms and notices remain in force.

Unofficial project; not affiliated with Rockstar Games, Sony or upstream authors.

### Español

Solo primera persona: carga el ELF una vez, entra al modo historia y espera el aviso. Pulsa **R3 + flecha derecha** a pie. Al cerrar y abrir el juego se vuelve a aplicar automáticamente; después de reiniciar la PS5 debes cargar el payload de nuevo. Solo para FW 14.40 y PPSA01547 01.003.001. No uses otros parches de primera persona al mismo tiempo.
