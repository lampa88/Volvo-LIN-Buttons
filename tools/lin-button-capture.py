from collections import Counter
from datetime import datetime
from pathlib import Path
import sys
from time import monotonic

import serial

root = Path("work") / sys.argv[1]
root.mkdir(exist_ok=True)
phase_file = root / "phase.txt"
log_file = root / "capture.log"
if phase_file.exists() or log_file.exists():
    raise SystemExit("Existing capture; stopped before using COM4")

port = serial.Serial(port=None, baudrate=115200, timeout=0.12, write_timeout=1)
port.port = "COM4"
port.dtr = port.rts = False
settings = ((0x07, 7), (0x09, 4), (0x10, 7))
seen = set()
counts = Counter()
with port, log_file.open("x", encoding="utf-8", buffering=1) as log:
    port.reset_input_buffer()
    start = monotonic()
    log.write(datetime.now().astimezone().isoformat() + " COM4 @ 115200 baud\n")
    while monotonic() - start < 180:
        phase = phase_file.read_text(encoding="ascii").strip() if phase_file.exists() else "vila"
        if phase == "slut":
            break
        for frame_id, length in settings:
            port.write(f"poll {frame_id} {length} 1 100\n".encode())
            port.flush()
            deadline = monotonic() + 2
            while monotonic() < deadline:
                line = port.readline().decode(errors="replace").strip()
                if f"ID=0x{frame_id:02X} " in line:
                    log.write(f"{monotonic()-start:07.3f}s phase={phase} {line}\n")
                    counts[phase, frame_id] += 1
                    if phase not in seen and "checksum_enhanced=match" in line:
                        print(f"CAPTURING {phase}: {line}", flush=True)
                        seen.add(phase)
                if line == "TX disabled.":
                    break
            else:
                raise SystemExit(f"Lost TX-disabled marker after ID {frame_id:02X}")
for (phase, frame_id), count in sorted(counts.items()):
    print(f"{phase} ID=0x{frame_id:02X} samples={count}")
