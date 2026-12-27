# Automotive display stack

Three small instruments for answering different debugging questions. The examples use invented layer IDs and timestamps. They run independently of AOSP and vendor code.

```mermaid
flowchart TD
    A[Application buffers] --> B[SurfaceFlinger]
    B <-->|Validate and present| C[Hardware Composer]
    C --> D[DRM / KMS]
    D --> E[Display controller]
    E --> F[DSI serializer]
    F -->|GMSL| G[Deserializer and panel]
```

This is an example hardware path. The C model below illustrates a buffer contract, not a complete HAL implementation.

## Run the lab

On Ubuntu install build-essential, libdrm-dev and python3. Run `make test` from the root. It builds two C binaries, runs the composer and timing checks and checks error handling against /dev/null. No display is required.

### 1. Why did two unknown layers appear?

[composition.c](composition.c) first asks for the changed-layer count. The set then shrinks. In this model IDs are positive. A consumer using the original allocation reads two untouched slots.

```text
If capacity is sent (5): 12 18 32 0 0
Using written length (3): 12 18 32
PASS: shrink, truncation, zero capacity and empty frame
```

Return the written count on every fill, propagate truncation and size the outgoing array accordingly. Filtering out zero would hide the error and still leak stale nonzero values. A sentinel immediately beyond a one-slot buffer checks the write boundary.

### 2. Did a delayed frame spend longer in composition?

Run `python3 timing.py frames.csv`. In the [synthetic fixture](frames.csv) the matched events share one millisecond clock. Both frames take 4 ms to submit and 3 ms from submission to commit. The final interval rises from 9 to 26 ms. The additional 17 ms is downstream of the commit marker in this example.

Check fence completion, vblank alignment and queue depth next. These timestamps locate a delay but cannot establish its cause or measure optical touch-to-photon latency. A presentation timestamp is not a light sensor.

### 3. Does KMS see the output?

Run `./connectors /dev/dri/card0` on a development system with read access. [connectors.c](connectors.c) lists cached connector state and mode counts with DRM ioctls. It does not request master or change a mode. A hotplug can invalidate an ID between the two calls. Re-run after the topology settles. This sample caps the inventory at 128 connectors.

A connected connector alone does not verify the serializer link or panel backlight. Check the bridge status and test pattern separately.

[Linux DRM UAPI](https://docs.kernel.org/gpu/drm-uapi.html) · [Anil Prajapati](https://github.com/nilprajapati97)
