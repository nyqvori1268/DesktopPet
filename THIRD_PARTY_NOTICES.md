# Components and artwork

DesktopPet uses native Windows Win32, GDI, GDI+, CNG, Windows Runtime and the
Microsoft C++ Runtime. These Microsoft components remain governed by their
respective Microsoft/Windows/Visual Studio terms; the project's MIT license
relicenses none of them. No Electron, WebView, Unity or third-party runtime
framework is bundled.

The built-in procedural pixel pets, effects, original geometric test fixtures
and bundled dialogue are original project assets covered by this project's
MIT license. No third-party character artwork is included in the public
release. Imported custom artwork belongs to its respective rights holders;
users must have permission for their intended use and redistribution. The
project's MIT license grants no rights to those imports.

CMake, GitHub Actions and optional development/test tools are not runtime
components and are not bundled in the executable distribution.

The six ocean pets in v1.3.0 use the original GIF artwork explicitly supplied
for this project by the user (DesktopPet-v1.3.0-OceanPets-GIF). No web artwork
was downloaded. Cropped, losslessly indexed frames are embedded in the main
executable; source hashes and crop coordinates are recorded in
assets/ocean/provenance.json. Existing procedural pet artwork is unchanged.
Pillow is an optional developer-only conversion tool, not a runtime dependency
and not bundled in the Store package. See docs/OCEAN_PETS.md.

The renewed cat/dog/budgie/cockatiel/panda atlases are original project artwork generated for this task with the built-in image generation tool; no web or licensed character artwork was imported. They remain covered by the project MIT license. Retained source atlases and prompt specifications are in assets/renewed/source; Pillow remains a developer-only conversion dependency.

The v1.5.0 corrected cat poses and expanded marine key-pose atlases were generated with the built-in image generation tool using existing project artwork as identity references, then processed with deterministic, nearest-neighbor palette/animation tooling. They are project artwork under the same MIT license. The six original ocean OCPs and their provenance remain unchanged in source; the new marine clips are embedded instead. Source atlases, generation specifications and conversion records are retained in assets/ocean/source and assets/renewed/source/cat-corrections.png. No web images, licensed third-party characters, new runtime libraries or audio were added.

The 1.7.0 nameplates, speech-bubble frames and navigation marks are original project vector geometry under MIT (src/decoration.h and src/settings_center.h). They contain no MapleStory, Chiikawa or other third-party game/character graphics. Reference screenshots are not distributed. No new runtime framework or artwork download service was added.

## DesktopPet 1.7.1 navigation drawings

The eight geometric animal line drawings in `src/animal_icons.h` are original DesktopPet code distributed under the project MIT LICENSE. No third-party animal image, emoji, character asset or font glyph is used. Source integrity is recorded in `docs/V171_ICON_INTEGRITY.json`; the original 238 asset/data hashes remain unchanged.

## DesktopPet 1.7.2 supplied navigation PNGs

Eight 96x96 RGBA PNGs in assets/icons/navigation were supplied by the user in DesktopPet_Animal_Icons_96px.zip and included unchanged under the maintainer's explicit instruction for DesktopPet distribution. No separate license text accompanied the ZIP; this notice records provenance and does not assert third-party authorship or additional licensing terms. Original filenames, exact byte hashes, dimensions and page mapping are in docs/NAVIGATION_ICONS.json and docs/NAVIGATION_ICONS.md. The existing MIT vector icons remain as the safe fallback. The original 238 asset/data hash entries are unchanged; the eight new PNGs extend the full integrity list to 246 entries.
