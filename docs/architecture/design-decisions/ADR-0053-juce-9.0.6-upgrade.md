# ADR-0053 — JUCE 9.0.5 to 9.0.6

**Status: Proposed; human Architecture Review and manual acceptance pending.** 2026-12-01 UTC.
This candidate selects the official JUCE 9.0.6 commit `654bdbc7a9db0dae90849b44abe91f339e9f0768` instead of
9.0.5 `d60b7a78030661574a615b586d9325ba7a7fa7dd`. It amends the previous pin only if approved.

## Decision and scope

Keep the immutable FetchContent pin, codec exclusions, local comparison path, product formats,
compiler and DSP settings. Refuse old 9.0.5 cache fields before fetching, without changing
custom pins or the local comparison path. Parameter IDs, serialization, latency and product
identity are intended to remain unchanged. A human with DSP/audio context must review the
change and its validation before integration; no release or merge is authorized by this ADR.

## Upstream and compatibility review

The [official release](https://github.com/juce-framework/JUCE/releases/tag/9.0.6) and
[breaking changes](https://github.com/juce-framework/JUCE/blob/9.0.6/BREAKING_CHANGES.md)
identify the tag and a change to deprecated `MessageBoxOptions::makeOptionsYesNo` keyboard
dismissal. No direct use was found in this project's `src/`. JUCE requires C++17 (C++20 for
Windows MIDI Services); this project retains C++23. Upstream lists Xcode 12.4, VS 2019 and
GCC 7/Clang 6 as minimum build tools, and Windows 10 1607/macOS 10.11 as deployment minima;
the product's stricter declared platform, compiler, ISA and ABI requirements still apply.

The `juce_dsp`, `juce_audio_basics`, and `juce_data_structures` module differences are version
metadata only. APVTS source is unchanged. That is source evidence, not proof of identical audio
or state across hosts. Upstream modifies VST3 Windows REAPER DPI handling and null context-menu
handling, AU parameter value-string ownership, OpenGL drawing, popup accessibility/focus, native
window ordering, and `File` path handling. Exercise editor menus, scaling and lifetime, file/preset
operations, AU/VST3 host integration, parameter lists, saved sessions, latency and PDC on real
hosts. AAX 2.10 is bundled upstream, but is not a product format. JUCE's SPDX package entries
change the AAX SDK from 2.9 to 2.10; no other package was added or removed in the normalized
9.0.5/9.0.6 inventory comparison. Licensing and compiled-component checks remain required.

Preset selection restore calls `File::isAbsolutePath` on the stored `userFile` field.
On Windows, JUCE 9.0.6 no longer treats drive-relative forms such as `C:foo` as absolute;
the subsequent `getChildFile` path also changes. Normal encoding writes a bare direct-child
name or a full path, but hand-edited or unusual legacy state can contain such a value.
Compare restore/selection behavior for those values and valid drive and UNC paths on Windows;
the source review alone does not establish cross-version equivalence.

## Required evidence and rollback

The full existing CI matrix, DSP and state suites, old/new engine comparison, pluginval at the
configured strictness in both modes ×3, compatibility checklist, native host/editor checks and
Level-5 listening remain required. No prior 9.0.5 attestation is transferred to this target.
Do not weaken test expectations, compiler/ABI requirements, or validation to accommodate the
upgrade. Validation results and outstanding checks are recorded in the PR; passing automation
does not constitute human review. Roll back by reverting this candidate and resetting both cached
JUCE fields before rebuilding the previous verified commit.

## Review fields — 2026-12-01 UTC

**Context and problem.** Main uses 9.0.5; the requested 9.0.6 update changes framework
host and file behavior, so source review and compatibility evidence must precede acceptance.

**Options.** Retain 9.0.5 until the new evidence and review are complete, or adopt the
immutable 9.0.6 pin with the existing gates. A mutable tag would weaken reproducibility and
is not proposed. This candidate proposes the second option; the human decision is pending.

**Consequences.** The cache guard requires both stale fields to be reset; explicit local
comparisons remain available. Windows path and native host behavior require the checks above.
No parameter, format, latency or state-contract change is authorized by this proposal.

**Related code.** `CMakeLists.txt`, `cmake/VerifyJuceSource.cmake`,
`tests/juce_cache_tests.py` and `src/PresetManager.cpp`.

**Evidence and confidence.** The [PR](https://github.com/skyRolly/Anabasis/pull/65)
records tested commit identities, CI, bounded Linux VST3 comparisons and unresolved checks.
The pin and cache guard are source-verifiable; native DAW compatibility, full component
re-verification and Level-5 acceptance remain unverified.
