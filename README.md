# GraphCV (Multi-frame Parallel Demo)

Lightweight, header-only(ish) C++ framework to build a static compute graph and execute nodes in parallel
across a configurable thread pool. Includes trace logging and a Python visualizer to show multi-frame
timelines.

## Build

```bash
cd graph_CV_multiframe
mkdir build && cd build
cmake ..
make -j
```

## Run

Single-frame & small multi-frame example:
```bash
./test_graph
```

Explicit multi-frame parallel demo:
```bash
./test_multiframe
```

Both executables emit `trace.log` (overwritten on each run).

## Visualize the timing

```bash
python3 scripts/trace_visualizer.py trace.log
```

You’ll see a Gantt-style chart with rows grouped by **frame**, showing which thread ran which node
and for how long.

## Configure parallelism

You can choose how many worker threads the scheduler uses:
```cpp
srib::Scheduler sched(graph, 8); // 8 workers
sched.run(5);                    // 5 frames
```

## Notes

- The simple scheduler here does not yet enforce graph edge dependencies; it demonstrates **inter-frame parallelism** by enqueuing all nodes of each frame into the thread pool. You can evolve it into a dependency-aware scheduler later.
- `trace.log` format: `type(B/E),node,frame_id,timestamp_us,thread_id`.
