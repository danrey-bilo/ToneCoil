# ToneCoil editor

The standalone app and plug-ins share one editor. JUCE owns the session, library, audio graph and devices. React displays snapshots and sends typed requests through the [local bridge](src/api/index.ts).

**Signal chain** opens the board. Click the preset name to browse factory and personal presets. Open **Library**, choose a category, then browse or search the devices in it. Use **Categories** to return to the overview. **Tuner** works with the live input. **Settings** contains audio, language, zoom, local imports and advanced sound checks.

## Run and verify

Use Node.js 22 or newer and npm in this directory. The lockfile pins esbuild for both the development server and the embedded production build. After a bundler update, check the loopback preview and rebuild a native target so WebView loads the same assets.

```sh
npm ci
npm run build
npm test
npm run dev
```

The build validates the [translation catalog](src/i18n/catalog.json) and diagnostic aliases, checks TypeScript and writes the production bundle to `dist/`. The optional development server prints a loopback URL. Its browser preview uses an empty model. Test audio, file imports, device changes, preset persistence and live gestures in a [native build](../docs/development.md).

[Web.cmake](Web.cmake) uses a separate copy of the frontend under the CMake build directory and embeds the resulting HTML, JavaScript, CSS and localization data. Keep runtime imports under `src/` and `node_modules/`.

## Pedalboard

The two channel converters use a shared [fork graphic](src/board/ChannelFork.tsx) with a 64 px separation between L and R ports at 100% zoom. Both stereo cables pass straight through consecutive shared devices. A single-channel pedal only diverts its own cable. During placement, the upper, middle and lower positions indicate L, Stereo and R. A click in the library adds the module to all current channels.

[PatchBoard](src/board/PatchBoard.tsx) keeps the full width of the window. **Library** opens the centered [ModuleBrowser](src/modules/ModuleBrowser.tsx). [usePlacement](src/board/usePlacement.tsx) captures the pointer on a library card or an existing module. The dialog and backdrop disappear during a drag. Keeping the card mounted preserves capture and the library subscription until release or cancellation. In a scrolling list, vertical swipes on the name scroll the results while the icon always starts a drag.

[boardLayout](src/board/boardLayout.ts) supplies both the drawn cable geometry and the insertion targets for [dropTarget](src/board/dropTarget.ts). An empty board accepts a drop anywhere on the canvas. During a drag, `makeRoom` offsets the displayed tiles and paths while the original segments remain the hit targets. [PatchNodes](src/board/PatchNodes.tsx) draws a device preview only during a drag. The plain canvas uses passive SVG paths. Hidden React Flow handles keep the port geometry. Keyboard focus stays on the devices. A patched insert carries the exact destination, previous source, both port numbers and the version captured on pointer down. A serial insert uses the chosen channel and the following instance or the end sentinel. Moving preserves the instance ID. Dropping over the bin removes an effect. A new board gets its mono, L and R cables from the native routing map. Mono to Stereo supplies both lanes directly and Stereo to Mono takes both inputs. Drop an effect on the desired lane. A single physical monitor folds the two routes at the output. The older port editor is available for existing wired presets.

[useBoardView](src/board/useBoardView.ts) controls panning, focus and explicit zoom. Its bounds include empty branches. With an icon and declared `tile` dimensions the device has its own footprint. Other modules use the desktop fallback square. Board length never changes the scale. The desktop client targets Full HD and larger workspaces with a fixed 116 CSS pixel fallback tile. [useBoardZoom](src/shared/useBoardZoom.ts) persists the zoom chosen in **Settings → Interface** in local storage. With storage disabled the setting lasts for the current editor session. Panning and zoom leave the preset clean.

The preset title opens the preset browser. The editor uses preset generation and edit revision to reject stale requests. The native session owns the undo stack. The [keyboard handler](src/shared/useEditorShortcuts.ts) supports opening and saving presets and leaves native text editing shortcuts alone.

## Input and output

[InputStatus](src/shared/Levels.tsx) shows the input mute button in the header. Sample rate and DSP load appear in [Settings](src/pages/Settings.tsx). While muted the native bridge suppresses unchanged live readings and stops the tuner timer. A forced snapshot always seeds a new editor. [Levels](src/shared/Levels.tsx) overlays a [Range](src/shared/Range.tsx) on each meter bank. The meter shows peaks from −72 to 0 dBFS. The handle sets gain from −60 to +12 dB in 0.1 dB steps. Clicking a gain readout sends `trim` with 0 dB for input or the initial output level for output (−12 dB by default). Clearing a clip uses a separate command.

## Working with modules

1. [ModuleBrowser](src/modules/ModuleBrowser.tsx) starts with category counts. [Family mappings](src/modules/families.ts) group pedals and effects while preserving publisher names for unknown families. Search works inside the selected category. NAM and IR remain available when empty. A completed import opens its category with the new files first. Cancelling leaves the search intact. The file selector on an [audio pedal](src/modules/AudioPedal.tsx) opens only compatible files. The host supplies waveform peaks, duration and channel count for IRs. The volume control edits `output_db` relative to the measured level. A snapshot can omit an unchanged `library` field. `applySnapshot` retains only that list and accepts a fresh array on any change.
2. [Chain](src/board/Chain.tsx) selects by slot instance and preset generation. A click opens the centered device panel or the generic inspector. A drop selects a module and leaves the board visible. Click the backdrop to close the panel. Only a newer `slotParameters` update for the selected instance can override the fields in a full snapshot.
3. [EquipmentPanel](src/modules/EquipmentPanel.tsx) reads the panel layout and binds artwork anchors to prepared parameter keys. [ModuleParameters](src/modules/ModuleParameters.tsx) supplies the inspector for devices without equipment artwork. A combo exposes only the amplifier and cabinet views. Missing artwork in a declared view shows a localized error. Retry the image or use **Module settings** for direct controls. A panel can expose choices, stepped or continuous controls and compatible banks of faders.
4. [ModuleRecovery](src/modules/ModuleRecovery.tsx) groups missing instances by opaque module ID. The host's `localAudio` flag determines whether to offer the original file import. For a missing built-in device, open the slot to replace it or turn on bypass.

Keep the signed defaults and device identities in the corresponding collection. Put shared hardware in [hardware](../hardware/), and translated presentation text in the editor catalogs. Use the existing [commands](src/api/commands.ts) for edits. Keep the [native commands](../src/adapters/web/CommandNames.def) and [host handlers](../src/infrastructure/desktop/editor/WebCommands.cpp) in step with the editor.

## Updates and translations

[createLiveFeed](src/api/liveFeed.ts) separates the board status, level meters and DSP readout. A repeated frame keeps the old snapshot. Only the relevant view subscribes to fast-changing peaks and DSP load. On Windows the initial editor signals `boardPainted` after the first faceplates decode. The fallback timer in the host also covers a failed or hidden WebView.

[The editor client](src/api/client.ts) passes both the current model and the last complete snapshot to its subscriber. Use the current model for commands, permissions, history and live parameters. The modal board keeps the last snapshot underneath while the hardware panel consumes each edit. A complete snapshot or closing the dialog redraws the board. Compare field contents only at the [render boundary](src/modules/hardware/HardwareControl.tsx). Edit hooks use the incoming object identity to acknowledge or reject a pending gesture.

The shipped languages are English, Russian, Ukrainian, German and French. The application stores one language preference per data profile. Changing language keeps the current signal chain and parameter values.

1. Add application text, accessible labels and native diagnostic messages to [catalog.json](src/i18n/catalog.json). Preserve every placeholder in all five translations. Map legacy diagnostic strings in [legacy_diagnostics.json](src/i18n/legacy_diagnostics.json).
2. Add device descriptions by UUID and control labels by their original English key in [devices.json](src/i18n/devices.json). The native host reads this file from its own embedded resources. Existing package translations supply the original English and Russian descriptions unless a row explicitly overrides them. For labels such as `Band1600`, keep the stable key and add a readable English caption in the `en` column. The hardware lettering stays on the original artwork. The [Tweed readout](src/modules/tweed/text.ts) and [control hints](src/modules/hardware/controlName.ts) use translated names and [display units](src/modules/unitText.ts).
3. Keep hardware lettering, raw microphone and room capture names, port names, model IDs, preset titles and numeric wire values stable. Use the locale decimal separator for text. Accept a comma or period in an editable level.
4. Run `node validate-catalog.mjs`, `npm test` and the native catalog test. On a small window check menus, faders, keyboard focus and the longest device names after a live language switch.

## Display sizes

The [hardware renderer](../hardware/renderer/) builds reusable WebP atlases and lossless display layers. The editable sources and full zoom assets stay available. The [lighting code](src/modules/hardware/lighting.ts) measures the unrotated control, uses the display pixel ratio and shares one image per finish. All controls in a resize batch use the largest required source for that finish. Old decode callbacks cannot overwrite a more recent zoom level. Inactive decoded atlases are limited to 24 MiB for up to 2.5 seconds.

[The density observer](src/modules/hardware/pixelDensity.ts) shares one resolution query between the panel, grille, cables and moving controls. A host may move a window to another display without changing its CSS size. After changing monitors, confirm that detail returns at the new scale, then move back and close the editor. No interval runs while it is idle.

[SurfaceLayer](src/modules/hardware/SurfaceLayer.tsx) selects the smallest static image with at least 1.25 source pixels per device pixel on both axes. The full master is the fallback. The generated [surface index](src/modules/hardware/surfaceSizes.json) uses paths relative to `hardware/art/` without extensions. Each entry lists width and height in pairs. A second pair gives the smaller level for tall 4×12 cabinets. Set `fitViewport` only for a full-face shell or pattern defined in SVG `defs`. Leave grilles, perforations, panel lettering and moving parts separate.

Each speaker in the four 4×12 cabinets has its own 576 px level and 1152 px master. Satch 60 and Satch Green also have separate half-size grille layers. Below 513 physical pixels across the Green grille, use its calibrated 394 × 387 swatch to avoid moiré. Verify both sides of that threshold, the transition to the full master, the exposed speakers and a return from zoom. Check `SVGImageElement.decode()` for every visible layer before measuring a complete cabinet. The first frame alone can precede the grille.

[Hardware paths](src/modules/hardware/hardwareFiles.ts) use the built-in `/factory/hardware/` prefix. The comparison builder binds [embedded resources](atelier/embeddedHardware.ts) to the same functions, so the one-file previews can change resolution without a local server. Build `frontend/atelier/build.mjs` before `frontend/atelier/compare.mjs` and pass the device slug to the second command. `TONECOIL_ATELIER_OUTPUT` chooses the workshop directory. `TONECOIL_COMPARISON_OUTPUT` chooses the parent directory for individual previews.

For controls, [atlasSizes.json](src/modules/hardware/atlasSizes.json) lists the available cell dimensions. A smaller cell must retain a 20% raster margin. The Jazz head uses a strip cropped from its master shell. The Tweed indicators retain their original [registration](src/modules/tweed/parts.json).

[Row sizes](src/modules/hardware/rowSizes.json) identify dials with large 8 × 8 lighting sheets. For a smaller display level the row cell must agree with the atlas size. For an original-size set it must match the renderer profile. [AtlasRows](src/modules/hardware/atlasCache.ts) pins the visible samples and a neighbour, then requests the remaining light samples on hover, focus or movement. The main atlas remains the fallback if a row is missing. Test the first drag immediately after touching the dial and again across the boundary between two rows.

[FittingLayer](src/modules/hardware/FittingLayer.tsx) uses one sheet for a set of isolated corner protectors, feet or fasteners. The [packing tool](../hardware/renderer/fittings.cjs) splits only along fully transparent gaps. It keeps the original resolution and a guard around each region. After encoding it restores each pixel to the original coordinates and verifies the entire alpha channel and all visible colours. Register a source only if it has separate parts and a large empty area. Keep the original in `hardware/art/stock` as the fallback. Rebuild the [placement table](src/modules/hardware/fittings.json) with the assets.

Run these commands from the **repository root**. Use the pinned image dependencies. The check regenerates the levels in memory and compares the pixels and dimensions.

```sh
npm ci --prefix hardware/renderer
node hardware/renderer/display.cjs --check
node frontend/atelier/build.mjs
node hardware/renderer/check-atelier.cjs
node hardware/renderer/check-motion.cjs
```

Run `node hardware/renderer/display.cjs` after changing masters. Pass an atlas ID to limit the rebuild, or use `--rows-only`, `--stock-only`, `--jazz-only`, `--fittings-only` or `--tweed-only`. The optional `TONECOIL_ATELIER_OUTPUT` redirects the workshop build. Pass that directory to both check scripts and set `TONECOIL_ART_QA` to redirect reports. Inspect full and normal zoom on the actual device panel. The [hardware manual](../docs/ru/hardware.md) covers reference photographs, separate layers and motion checks.

## Tests

| Suite | Coverage |
| --- | --- |
| [Web API](tests/api.test.mjs) | Standalone client, subscription lifetime, command transport, incompatible versions and incremental snapshots |
| [Board routing](tests/boardRouting.test.mjs) | Fan-out, cycles, signal tracing, nested branches, cable hit detection, preview offsets, stale drops, tile labels and a 256-slot viewport |
| [Runtime](tests/performance.test.mjs) | Snapshot isolation, pixel density changes, sheet bounds, image leases and stale decode recovery |
| [Tweed Custom](tests/tweed.test.mjs) | Physical control counts and reset positions against the factory defaults |
| [Hardware](tests/hardware.test.mjs) | Physical control inventory, microphone geometry, motion and pressure |
| [Localization](tests/localization.test.mjs) | Language fallback, placeholders and native diagnostics |
| [Module panels](tests/modulePanels.test.mjs) | Catalog search, unknown categories, recovery, draggable cards and server-rendered controls for synthetic descriptors |

Node tests run without a browser or audio device. Also exercise the affected interactions inside a native WebView.

To check card resizing on Linux, use WebKitGTK with Noto Sans at 120 DPI. In **Library → Amps**, search for `Mesa`. Resize the open window from 915 × 690 to 801 × 648 and back. When the Mark III name wraps, the card should grow to keep the collection label inside its bottom edge. It should shrink again when the name fits on one line.
