# JUCE 9.0.7 upgrade review

## Decision and scope

On 2026-12-13 UTC the owner approved the Architecture Review implementation
scope for the shared JUCE 9.0.7 upgrade. Merge, release, native-host and
Level-5 acceptance are separate and remain open. The candidate base is
Anabasis main `93fb3694812665084f281c3116c6ec1540f5bc27`.
The old and new upstream commits are respectively
`654bdbc7a9db0dae90849b44abe91f339e9f0768` and
`ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a`. The latter is the direct commit
of the official 9.0.7 tag, not a floating tag used by the build. The Anamorph
candidate independently selects the same upstream commit.

## Upstream source audit

The official comparison reports 82 commits and 216 changed files. Relevant
changes include AudioBlock per-channel allocation alignment, AudioBuffer
allocation overflow handling, VST3 state-stream and host validation, AU state
validation and non-parameter state notifications, Windows DPI and vblank
lifetime handling, graphics, file paths and format readers. APVTS and the
Linkwitz-Riley filter source files are unchanged across these commits. APVTS
`ParameterAdapter::parameterValueChanged` still assigns its `std::atomic<float>`
`unnormalisedValue` using the default sequentially consistent store. This
source evidence does not establish bit-identical audio or host compatibility.
The source SPDX inventory has 63 package records at each pin; package name,
version, licence and download tuples match after normalizing JUCE's own version.
The VST3 SDK tree is unchanged. Ogg's licence copyright line changes upstream;
`NOTICE` now retains the distinct Ogg and Vorbis copyright lines. Per-object
compiled-component and platform attribution checks remain required.

JUCE's LookAndFeel V2 and V4 CallOutBox background code no longer explicitly
disables the cached image backup. The dependency-policy internal-source
register names both files; its GUI assumptions and native behavior must be
rechecked against the new source. Anabasis adds no native JUCE overlay here.

## Preliminary validation snapshot

Local preliminary checks on 2026-12-13 UTC: the cache migration suite passed
27 tests. A first 9.0.6 baseline build was killed during a large Clang test
translation unit while concurrent builds exhausted the container memory limit;
that is a resource failure, not a 9.0.7 result. A serial retry built the
baseline suites; DSP passed 795 checks and State passed 1,638 checks. A
test-owned session written by the 9.0.6 processor re-saved byte-identically
on two independent baseline reads. Their six slot/rate raw audio renders were
byte-identical across reads and had distinct hashes. The 9.0.7 build and
cross-version comparison were still running when this record was written.

The old/new `AnabasisEngineRepro` binaries built with Clang 22.1.8 on
Linux and their two printed channel-RMS cases matched to nine decimal places
(output SHA-256 `af106bb522789a8b38fd30753cbd5d0c6c66f22f1c1bed6b44b8f938a2395bff`).
This is a bounded decimal comparison, not an audio bit-identity proof.

At that checkpoint, the complete candidate record and platform CI were still
outstanding. See the completed results below. Named-host, PDC, callback
performance and Level-5 acceptance remain separate. No release or merge is
authorized by this worklog. Historical ADR-0053 remains Proposed with its
recorded review boundary; this worklog does not invent an earlier approval for
the integrated 9.0.6 pin.

## Completed comparison and hosted validation

On 2026-12-13 UTC, the Linux x86-64 Release comparison used Clang 22.1.8.
The 9.0.6 baseline used Anabasis main
`93fb3694812665084f281c3116c6ec1540f5bc27`; the 9.0.7 test binaries used
production and test inputs from `abbbaf210d125abc70c52de87fa6f2712b0d366f`.
Those `src/`, `tests/` and `CMakeLists.txt` inputs are unchanged on hosted
head `f1fb304947a04487b02cfa4cee03f1880131d509`. The respective JUCE sources
are the two immutable commits recorded above.

Commands included `python3 tests/juce_cache_tests.py`, the built
`AnabasisTests` and `AnabasisStateTests` executables for each pin, and
`python3 worklogs/juce907-review/build_session_probe.py BUILD OUTPUT` for
each build. State and session probes used a private Xvfb. Both pins passed
795 DSP and 1,638 State checks; the cache suite passed 27 tests. The
9.0.6-written session and both 9.0.6 and 9.0.7 re-saves matched byte for byte,
as did the restored parameter, slot and latency listings. Six slot/rate
renders matched in all 1,843,200 raw audio bytes. The session SHA-256 was
`721a73ecaf8236da888dad8c6d078ce3b948e03b8785390961e8ac9d983e31bb`;
the compared audio SHA-256 was
`4982fd3ef2db1892036439a07009a3980f17e8702bade418ca9f9f69fd244895`.
A corrected one-byte negative control rejected a changed render; an earlier
invalid control setup remains in the evidence. These are finite comparisons,
not a universal bit-identity or native-host claim.

The old and new Linux VST3 builds were also run through
`AnabasisChannelProbe <bundle> --format vst3 --assert-discriminating`.
All 33 printed scenario rows matched at nine decimal places, with four
declared and no undeclared collapses; their module identity files matched
byte for byte. The representative per-object component audit passed on Linux;
other-platform compiled-component attribution remains outstanding.

[Local evidence](https://github.com/skyRolly/Anamorph/blob/4eac5ed4fc4f74e76aa31d9fbc53bfa039620f97/worklogs/juce907-evidence/JUCE907-local-evidence-preliminary.zip)
retains build and suite logs, probe outputs, raw session renders, object-audit
logs and their manifest. The [VST3 addendum](https://github.com/skyRolly/Anamorph/blob/15ef33bff027fd428193763f81e37c9b9c3968c4/worklogs/juce907-evidence/JUCE907-local-evidence-addendum.zip)
retains the channel-probe and module-identity comparison.

The [full push workflow](https://github.com/skyRolly/Anabasis/actions/runs/49140999867)
passed 11 jobs with two configured skips on hosted head
`f1fb304947a04487b02cfa4cee03f1880131d509`; all four PR workflows passed on
that head. The [CI snapshot](https://github.com/skyRolly/Anamorph/blob/9511889533144a6dcd3dd435b6ae1acbf37761ad/worklogs/juce907-evidence/JUCE907-final-ci-addendum.zip)
records the run, job and step identities. It does not validate a later head.
Named-host compatibility, PDC, callback performance and Level-5 listening
remain unexecuted; human merge and release approvals remain separate.

## Native Intel setup correction

On 2026-12-13 UTC, exact-head push run 49133424563 attempt 1 cancelled native
Intel job 151141849960 at its 60-minute limit while Homebrew built dependencies
for the optional ccache installation. The job did not reach project compilation
or tests. The Intel job now uses a working preinstalled ccache or compiles
directly, matching its existing optional-cache contract; its native architecture
assertion, build, tests, pluginval gates and timeout remain unchanged. A retry
of the earlier head is historical evidence, not validation of this correction.

## Integration — 2026-12-13 UTC

[PR #67](https://github.com/skyRolly/Anabasis/pull/67) merged into `main` as `6fa6fd563165d3bde19ce984461dd15a2c19d519` at 21:28:23 UTC. The merge tree equals the final reviewed head `8e4638d319a07fffcff079351b472f0be9aa9424`. The final-head [push Build & Validate](https://github.com/skyRolly/Anabasis/actions/runs/49156387495) and all four PR workflows succeeded. The [merged-main Build & Validate](https://github.com/skyRolly/Anabasis/actions/runs/49166231770), [CodeQL](https://github.com/skyRolly/Anabasis/actions/runs/49166231829) and [MSVC analysis](https://github.com/skyRolly/Anabasis/actions/runs/49166231827) are separate runs; their conclusions are not asserted here. Anamorph independently integrated the same upstream pin in PR #271. The finite Linux comparisons and representative Linux object audit retain their stated scope. Named-host compatibility, remaining platform attribution, Level-5 and release approval remain separate. No product version, tag or release asset is changed by this documentation reconciliation.
