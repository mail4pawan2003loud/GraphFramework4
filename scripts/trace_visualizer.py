#!/usr/bin/env python3
import sys
import matplotlib.pyplot as plt
from collections import defaultdict

def parse_trace(filename):
    events = []
    with open(filename) as f:
        for line in f:
            parts = line.strip().split(",")
            if len(parts) != 5: 
                continue
            kind, node, frame, ts, tid = parts
            events.append((kind, node, int(frame), int(ts), tid))
    return events

def build_tasks(events):
    starts = {}
    tasks = []
    for kind, node, frame, ts, tid in events:
        key = (node, frame, tid)
        if kind == "B":
            starts[key] = ts
        elif kind == "E" and key in starts:
            tasks.append((node, frame, tid, starts[key], ts))
    return tasks

def visualize(tasks):
    # Normalize time
    t0 = min(s for *_, s, e in tasks)
    tasks = [(node, frame, tid, s - t0, e - t0) for (node, frame, tid, s, e) in tasks]

    fig, ax = plt.subplots(figsize=(12, 6))

    # Group lanes by frame, show threads inside label
    lanes = defaultdict(list)
    for node, frame, tid, s, e in tasks:
        lanes[frame].append((node, tid, s, e))

    colors = {}
    y = 0
    yticks = []
    ylabels = []
    for frame in sorted(lanes.keys()):
        jobs = lanes[frame]
        for node, tid, s, e in jobs:
            if node not in colors:
                colors[node] = f"C{len(colors)%10}"
            ax.barh(y, e - s, left=s, color=colors[node], edgecolor="black", alpha=0.9)
            yticks.append(y)
            ylabels.append(f"F{frame}: {node} (T{tid})")
            y += 1
        # spacer between frames
        y += 0.5

    ax.set_yticks(yticks)
    ax.set_yticklabels(ylabels)
    ax.set_xlabel("Time (µs)")
    ax.set_title("Multi-frame Parallel Execution Timeline")
    # Legend
    handles = [plt.Rectangle((0,0),1,1,color=c) for c in colors.values()]
    labels = list(colors.keys())
    ax.legend(handles, labels, title="Node", bbox_to_anchor=(1.04,1), loc="upper left")
    plt.tight_layout()
    plt.show()

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python3 trace_visualizer.py path/to/trace.log")
        sys.exit(1)
    events = parse_trace(sys.argv[1])
    tasks = build_tasks(events)
    visualize(tasks)
