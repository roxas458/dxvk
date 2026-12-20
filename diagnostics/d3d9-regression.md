# D3D9 presentation regression investigation

Fork-only investigation notes; not an upstream patch. The reported GTA IV pause/menu stutter has not yet been reproduced by us.

## Establish endpoints

Build v2.7.1 and v3.0 using each revision's documented build instructions. Use identical game version, save, graphics settings, driver, display mode, refresh rate and Wine/Proton version (if applicable). Verify the good and bad endpoints before bisecting. Record the DXVK log and frame-time trace for three repetitions of normal play, pause/menu entry, menu idle and return to gameplay. Compare median, p95 and p99 frame times. Do not classify ambiguous runs.

## Bisect

In a separate clean checkout:

```sh
git bisect start v3.0 v2.7.1
# Build and test the selected revision, then choose one:
# git bisect good
# git bisect bad
# git bisect skip
git bisect log
# After saving the log:
git bisect reset
```

Only start after confirming endpoints. Skip unbuildable revisions; do not treat build failures as runtime regressions. Confirm the candidate commit and its parent with repeated runs.

## Instrumentation design

Measure monotonic CPU elapsed time around image acquisition, pending-present condition-variable waits, swapchain fence waits, frame latency waits and swapchain recreation. Distinguish CPU wall time from GPU execution time. Record present interval, frame ID, result codes and recreation count. Aggregate samples outside the hot path; compare instrumentation disabled and enabled to detect measurement overhead. Do not remove synchronization primitives without establishing their ownership and lifetime guarantees.

## Validation

Repeat on Windows and Linux/Wine where available, with VSync on/off and windowed/fullscreen modes. Run Vulkan validation separately from performance measurements. Capture driver and enabled extension information. A minimal D3D9 test should alternate normal rendering with low-workload menu-like frames; confirm that it reproduces the same measured symptom before using it as a regression test.

No runtime results, confirmed culprit or fix are claimed here. Check upstream contribution requirements before proposing any changes.
