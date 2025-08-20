import matplotlib.pyplot as plt
import pandas as pd

def parse_trace(file):
    events = []
    with open(file, 'r') as f:
        for line in f:
            parts = line.strip().split(',')
            if len(parts) != 5: continue
            etype, name, frame, ts, tid = parts
            events.append((etype, name, int(frame), int(ts), tid))
    return events

events = parse_trace('trace.log')

tasks = {}
for e in events:
    etype, name, frame, ts, tid = e
    key = (name, frame, tid)
    if etype == 'BEGIN':
        tasks[key] = ts
    elif etype == 'END' and key in tasks:
        start = tasks[key]
        end = ts
        plt.barh(f"{name}-F{frame}-T{tid}", end-start, left=start)

plt.xlabel("Time (µs)")
plt.ylabel("Tasks")
plt.title("Execution Trace Gantt Chart")
plt.tight_layout()
plt.show()
