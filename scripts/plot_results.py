"""Plot the simulation results saved in results/ into docs/images/.

Run after `simulate lighting` and `simulate parking` (or `make results`).
All values come from the CSV files written by sim/simulate.cpp.
"""
import csv
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parent.parent
RESULTS = ROOT / "results"
IMAGES = ROOT / "docs" / "images"

BLUE = "#257de0"
ORANGE = "#f47230"
TEXT = "#191919"
MUTED = "#666666"
GRID = "#e6e6e6"

# Pins of Receiver-Lighting.ino that change in the scenario.
PINS = [
    (2, "D2 front right"),
    (4, "D4 rear right"),
    (3, "D3 front left"),
    (5, "D5 rear left"),
    (6, "D6 right indicator"),
    (7, "D7 left indicator"),
]
COMMANDS = [(0, "3006 right blinker"), (5000, "3007 left blinker"), (10000, "3008 hazard lights")]
END_MS = 15000


def style(ax):
    for side in ("top", "right"):
        ax.spines[side].set_visible(False)
    for side in ("left", "bottom"):
        ax.spines[side].set_color(MUTED)
    ax.tick_params(colors=MUTED, labelcolor=TEXT)
    ax.grid(color=GRID, linewidth=0.8)
    ax.set_axisbelow(True)


def plot_lighting():
    events = {}
    with open(RESULTS / "lighting_trace.csv", newline="") as f:
        for row in csv.DictReader(f):
            events.setdefault(int(row["pin"]), []).append((int(row["t_ms"]), int(row["level"])))

    fig, axes = plt.subplots(len(PINS), 1, figsize=(10, 6.4), sharex=True)
    for ax, (pin, label) in zip(axes, PINS):
        t, y = [0], [0]
        for when, level in events.get(pin, []):
            t += [when, when]
            y += [y[-1], level]
        t.append(END_MS)
        y.append(y[-1])
        ax.fill_between(t, y, step=None, color=BLUE, alpha=0.18, linewidth=0)
        ax.plot(t, y, color=BLUE, linewidth=2)
        ax.set_ylim(-0.15, 1.3)
        ax.set_yticks([0, 1], ["LOW", "HIGH"], fontsize=8)
        ax.set_ylabel(label, rotation=0, ha="right", va="center", fontsize=9, color=TEXT)
        style(ax)
        for start, _ in COMMANDS[1:]:
            ax.axvline(start, color=MUTED, linewidth=1, linestyle="--")
    for start, name in COMMANDS:
        axes[0].text(start + 2500, 1.55, name, ha="center", fontsize=9, color=TEXT)
    axes[-1].set_xlabel("Receiver clock (ms)", color=TEXT)
    axes[-1].set_xlim(0, END_MS)
    fig.suptitle("Receiver-Lighting pin states for commands 3006, 3007, 3008 (simulation)",
                 fontsize=11, color=TEXT, y=0.995)
    fig.tight_layout()
    fig.savefig(IMAGES / "lighting_timeline.png", dpi=130)
    plt.close(fig)


def plot_parking():
    rows = {}
    with open(RESULTS / "parking_sweep.csv", newline="") as f:
        for row in csv.DictReader(f):
            rows.setdefault(int(row["threshold_cm"]), []).append(
                (float(row["true_cm"]), int(row["measured_cm"]), int(row["front_led"]))
            )

    fig, (top, bottom) = plt.subplots(2, 1, figsize=(8, 6), sharex=True,
                                      gridspec_kw={"height_ratios": [2, 1]})
    data = rows[20]
    true_cm = [r[0] for r in data]
    top.plot(true_cm, true_cm, color=MUTED, linewidth=1, linestyle="--")
    top.text(38, 39.5, "measured = true", ha="right", fontsize=8, color=MUTED)
    top.plot(true_cm, [r[1] for r in data], color=BLUE, linewidth=2, drawstyle="steps-post")
    top.set_ylabel("Printed distance (cm)", color=TEXT)
    top.set_title("Front parking sensor: printed distance and LED vs obstacle distance (simulation)",
                  fontsize=11, color=TEXT)
    style(top)

    for threshold, color, offset in ((20, BLUE, 0.0), (30, ORANGE, 0.06)):
        d = rows[threshold]
        bottom.plot([r[0] for r in d], [r[2] + offset for r in d], color=color, linewidth=2,
                    drawstyle="steps-post", label=f"threshold {threshold} cm")
        off_at = next(r[0] for r in d if r[2] == 0)
        bottom.annotate(f"off at {off_at:g} cm", (off_at, 0 + offset), xytext=(off_at + 1, 0.45),
                        fontsize=8, color=TEXT, arrowprops={"arrowstyle": "-", "color": MUTED})
    bottom.set_yticks([0, 1], ["LED off", "LED on"])
    bottom.set_ylim(-0.2, 1.3)
    bottom.set_xlabel("True obstacle distance (cm)", color=TEXT)
    bottom.legend(frameon=False, fontsize=8, loc="upper right")
    style(bottom)
    fig.tight_layout()
    fig.savefig(IMAGES / "parking_sweep.png", dpi=130)
    plt.close(fig)


if __name__ == "__main__":
    IMAGES.mkdir(parents=True, exist_ok=True)
    plot_lighting()
    plot_parking()
    print("saved docs/images/lighting_timeline.png and docs/images/parking_sweep.png")
