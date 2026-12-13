# ADR-0054 - JUCE 9.0.7 dependency candidate

**Status: Accepted for implementation.** The owner approved the Architecture
Review implementation scope on 2026-12-13 UTC. Merge, release, native-host
acceptance and Level-5 listening remain separate and are not approved here.

**Integration (2026-12-13 UTC):** [PR #67](https://github.com/skyRolly/Anabasis/pull/67) merged as `6fa6fd563165d3bde19ce984461dd15a2c19d519`;
its tree matches the final reviewed head. See `worklogs/JUCE907_UPGRADE_REVIEW.md`
for the integration evidence. This records the merge, not release or manual acceptance.

## Context and problem

At this proposal, main selects JUCE 9.0.6 at `654bdbc7a9db0dae90849b44abe91f339e9f0768`.
The official 9.0.7 tag resolves to the immutable commit
`ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a`. The Anamorph candidate selects
the same base independently. Each product retains its own validation and
approval records; Anabasis does not modify the sibling repository.

## Options

Retain 9.0.6, or select the immutable 9.0.7 commit and revalidate the
existing plugin, state and DSP contracts. A mutable tag would weaken the
existing reproducibility rule and is not selected.

## Decision

Select 9.0.7 by immutable commit and reject stale 9.0.6 default cache fields
until both values are reset. Keep the local comparison path, JUCE compile
flags, codec exclusions, product version, plugin identifiers, parameter IDs,
serialization, latency, DSP signal order, mode/adaptation behavior and
thread model unchanged. No new platform overlay or production dependency is
introduced by this decision.

## Consequences

Builds and comparisons must verify their actual JUCE source identity. Prior
9.0.6 CI and manual evidence cannot be relabeled as 9.0.7 evidence. The
historical ADR-0053 remains Proposed with its recorded review boundary even
though PR #65 integrated its pin; this decision does not invent that earlier
approval. The user-approved scope does not grant merge or release permission.

## Related code

`CMakeLists.txt`, `cmake/VerifyJuceSource.cmake` and
`tests/juce_cache_tests.py`.

## Evidence and confidence

The upstream comparison includes changes to `AudioBlock` channel alignment,
`AudioBuffer` allocation handling, VST3 state streams and Windows DPI, AU
state validation and host notification, graphics and vendored codecs. The
source SPDX package tuples are unchanged after normalizing JUCE's version;
Ogg's copyright line changes. Source inspection is not proof of bit-identical
DSP, state compatibility, realtime behavior or native host operation.

Build, old/new comparison and acceptance results are recorded in
`worklogs/JUCE907_UPGRADE_REVIEW.md`. Full platform CI and configured
pluginval runs passed on the recorded tested head; changed heads require their
own checks. Named-host compatibility and Level-5 acceptance remain required.
