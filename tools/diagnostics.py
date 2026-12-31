"""Read SANJO-1 D1 counters via USB MIDI without changing performance state."""
from pathlib import Path
import json
import sys

HEAD = [0x7d, 0x53, 0x4a]
SCENES = "산문 강산 설경 해무 궁 우중 월하 죽림 서울".split()


def decode(data):
    if len(data) != 87 or list(data[:2]) != [1, 2]:
        raise ValueError("Unsupported diagnostic frame")
    if any(v > 127 for v in data) or any(v > 15 for v in data[6::5]):
        raise ValueError("Invalid counter")
    (session, uptime, tour, turns, blocks, low, high, peak, late, xruns, faults,
     cpu, piece, enabled, mode, playing, frozen) = [
        sum(data[i+j] << (7*j) for j in range(5)) for i in range(2, len(data), 5)]
    budget = 256 * 24000000 / 44100
    return dict(session=session, uptime_s=uptime/1000, tour_s=tour/1000,
                automatic_turns=turns, blocks=blocks,
                render_avg_pct=round(((high << 32) + low)*100/(blocks*budget), 2) if blocks else None,
                render_max_pct=round(peak*100/budget, 2), late_blocks=late,
                xruns=xruns, protection_events=faults, current_cpu_pct=cpu,
                piece=SCENES[piece], tour=["ORDER", "SHUFFLE", "SINGLE"][mode] if enabled else "OFF",
                playing=bool(playing), frozen=bool(frozen))


def read():
    sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'base/tools'))
    from fm1_remote import FM1
    dev = FM1("SANJO-1 FM-1")
    try:
        for _ in range(3):
            dev.sysex(HEAD+[1, 1])
            frames = dev.frames(HEAD, 1, until=lambda f: f[:2] == bytes([1, 2]))
            for frame in frames:
                if frame[:2] == bytes([1, 2]):
                    return decode(frame)
        raise SystemExit("No D1 response. Check the firmware and USB MIDI connection.")
    finally:
        dev.inp.close()
        dev.out.close()


if __name__ == '__main__':
    print(json.dumps(read(), ensure_ascii=False, indent=2))
