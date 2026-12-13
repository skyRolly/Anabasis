# RELEASE_COMPATIBILITY_CHECKLIST.md

**JUCE 9.0.7 integration:** [PR #67](https://github.com/skyRolly/Anabasis/pull/67) is merged on main under [ADR-0054](../architecture/design-decisions/ADR-0054-juce-9.0.7-upgrade.md). Remaining compatibility, native/Level-5 and release acceptance remain separate; earlier results retain their original version scope.

**JUCE 9.0.5 human acceptance: PASS — owner-attested**, recorded 2026-11-04
(Asia/Shanghai). Level-5 listening and native/manual acceptance are complete for this upgrade;
this is separate from the historical 9.0.4 approval. Architecture Review remains Accepted.
Exact tested payload/environment details were not supplied; see the [reconciliation worklog](../../worklogs/2026-11-04-juce-905-review.md).
PR #60 is merged; no release publication is authorized.

This records broad acceptance for the integrated JUCE upgrade. It does not assert individual
named-host results or complete an artifact-specific release checklist. Exact tested source/payload,
execution date and environment fields remain NOT RECORDED; original release records are unchanged.

Hard compatibility gate. **Every box must be checked before a release ships.** This enforces
`docs/policies/COMPATIBILITY_POLICY.md` and its subset policies. A failed item blocks the release
(or requires the COMPATIBILITY_POLICY exception: ADR + migration + Architecture Review).

## Checklist

- [ ] **Parameter IDs unchanged** — diff the parameter set against the previous release; no `pid::`
      ID renamed or removed. (Display-name changes are allowed; record in CHANGELOG.)
      Ref: `docs/architecture/PARAMETER_REGISTRY.md`, `docs/policies/PARAMETER_COMPATIBILITY_POLICY.md`.
      *Automated:* the registry-snapshot test in `tests/state_tests.cpp` fails on any
      ID/name/order/range/automation-flag change vs `tests/fixtures/parameter_registry.snapshot`.

- [ ] **Macro mapping unchanged (or migrated)** — the Simple → Advanced mapping curves produce the
      same Advanced values for the same macro position as the previous release. The reason is
      **recall, not automation**: every saved session and preset stores a macro position, so a
      changed curve makes a user's saved master reload sounding different. (A recorded
      *macro-automation lane* cannot exist — the macros are non-automatable, and a lane on a
      managed parameter writes that parameter directly without consulting the mapping. Do not
      dismiss this item on the grounds that no such lane is possible; it is not what the item
      protects.)
      Ref: `docs/policies/MODE_AND_ADAPTATION_POLICY.md` invariant 6; ADR-0005.

- [ ] **Serialization schema verified** — no field removed or semantically changed; additions
      tolerate absence.
      Ref: `docs/architecture/SERIALIZATION_REGISTRY.md`, `docs/policies/SESSION_COMPATIBILITY_POLICY.md`.
      *Automated:* schema-shape + raw-exact round-trip + the legacy-format fixtures. The
      cross-version step below stays manual.

- [ ] **Presets migrated** — factory presets and a representative user `.anabasis` still load and
      sound identical. Parameter locks (Ceiling at minimum) still behave.
      *Partially automated:* the state suite proves save→reload structural equality + exclusion
      rules + factory loadability; "sound identical" remains a Level-5 check.

- [ ] **Pluginval passed (both modes)** — `run-pluginval.sh <strictness> deterministic` **and**
      `run-pluginval.sh <strictness> randomise` pass on all three platforms, where `<strictness>`
      is `ANABASIS_PLUGINVAL_STRICTNESS` from `.github/workflows/build.yml` — the one copy of the
      number. A literal here is a release checkbox that can be ticked against the wrong bar after a
      raise. Ref: `docs/procedures/TESTING.md` for the extraction snippet.

- [ ] **Latency reporting verified** — reported PDC matches the actual chain delay across the
      **lookahead × oversampling** matrix. The impulse must land at exactly `maxLookahead + OS` for
      **every** lookahead value, not merely at the ends of the range — that is what makes a padding
      bug a test failure rather than a host-sync complaint (ADR-0004; `procedures/TESTING.md`
      carries the same stimulus). With oversampling
      off, the reported value is exactly the **lookahead allowance** — the constant 10 ms maximum,
      *not* the engaged value (`DSP_POLICY.md` invariant 2, as amended by **ADR-0004**: the engaged
      lookahead is a read offset inside a fixed line, so browsing presets never moves host PDC).
      A build that reports the engaged value fails this item. A latency change between releases
      desyncs every saved session's PDC.
      Ref: `docs/architecture/LATENCY_MODEL.md`, `docs/policies/DSP_POLICY.md` invariant 2
      (which records why "reports 0" is **not** a reachable state at all: **ADR-0004** resolved
      OQ-010 as *no* zero/off lookahead position, and forecloses widening the 0.5–10 ms range).

- [ ] **Ceiling guarantee re-verified** — output never exceeds the ceiling (≤ 0.1 dBTP) under the
      hostile-input sweep, at every supported sample rate and oversampling factor.
      Ref: `docs/policies/DSP_POLICY.md` invariant 4.

- [ ] **Metering accuracy re-verified** — LUFS ≤ 0.1 LU against the EBU R128 vectors; true peak
      ≤ 0.1 dB. A metering regression is a correctness regression, not a cosmetic one: users make
      release decisions from these numbers.

- [ ] **Host matrix verified** — load in the target hosts and confirm load + automation + offline
      render + state restoration. Minimum: **Reaper (Windows)** and **Logic Pro (macOS / AU)**.
      Requires manual DAW testing.

- [ ] **Preset browsing checked against host automation recording** — a factory apply writes every
      non-excluded parameter through `setValueNotifyingHost` (required: it is what keeps the host's
      cached values, the APVTS tree and the editor attachments in agreement, and every other
      value-landing path in the build uses it). Stepping presets with ‹/› therefore emits up to ~46
      host notifications per step. Confirm in each target host that this does not record unwanted
      automation or mark the project dirty in a way the user would not expect. Investigated at
      round 46 and left unchanged: a silent write would make preset recall the one restore the host
      never sees.
- [ ] **Automation playback verified** — recorded automation on host-visible parameters plays back
      with unchanged meaning.

- [ ] **Session reload verified** — save a session in the previous version, load it in the new
      version: sound, preset name, dirty marker, both A/B slots and any parameter locks reproduce
      exactly.
      *Partially automated:* the round-trip + legacy-fixture tests prove the CURRENT binary reads
      the modelled older formats; the true vN−1-binary → vN load remains this manual step.

## If any box cannot be checked

Stop. Either fix the regression, or — if the change is intentional — satisfy the
`COMPATIBILITY_POLICY.md` exception: an **ADR** + a **migration plan** + **Architecture Review**
sign-off. Document the migration in `STATE_SERIALIZATION.md` / `PARAMETER_REGISTRY.md` and the
CHANGELOG.

## Notes

- The headless gate verifies several of these structurally (latency, bypass null, no-NaN, ceiling,
  registry snapshot), but **Host matrix**, **Automation playback**, **Session reload** and
  "presets sound identical" require manual validation — they cannot be fully proven headlessly.
- **For v0.1.0 specifically**: there is no previous release, so the cross-version items have
  nothing to compare against. That does not make them vacuous — v0.1.0 is where the baseline is
  *created*. Freeze the registry snapshot and a session fixture for the 0.1.0 format as part of
  the release, or every later run of this checklist has no baseline to diff against.
