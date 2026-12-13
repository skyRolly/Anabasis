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

## Validation status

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

The complete candidate validation record, exact source identity, commands and
results must be updated before review. CI, pluginval on all platforms, named
hosts, PDC, callback performance and Level-5 acceptance remain open until
executed. No release or merge is authorized by this worklog. Historical
ADR-0053 remains Proposed with its recorded review boundary; this worklog does
not invent an earlier approval for the integrated 9.0.6 pin.

## Native Intel setup correction

On 2026-12-13 UTC, exact-head push run 49133424563 attempt 1 cancelled native
Intel job 151141849960 at its 60-minute limit while Homebrew built dependencies
for the optional ccache installation. The job did not reach project compilation
or tests. The Intel job now uses a working preinstalled ccache or compiles
directly, matching its existing optional-cache contract; its native architecture
assertion, build, tests, pluginval gates and timeout remain unchanged. A retry
of the earlier head is historical evidence, not validation of this correction.
