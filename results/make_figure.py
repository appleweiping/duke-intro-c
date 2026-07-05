"""Render a bar chart of the measured Monte Carlo poker equities.

Runs the compiled `bin/poker` binary for three scenarios and plots the
win+tie equity per player. Produces results/equities.png.

Usage:
    D:\\Project\\_csdiy\\.venv-ml\\Scripts\\python.exe results/make_figure.py
"""
import subprocess
import re
import os
import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
POKER = os.path.join(ROOT, "bin", "poker.exe")


def run(args):
    out = subprocess.run([POKER] + args, capture_output=True, text=True,
                         cwd=ROOT).stdout
    equities = [float(m) for m in re.findall(r"([\d.]+)%\s*$",
                out, re.MULTILINE)]
    # every result row prints Win% Tie% Equity%; take the Equity column
    rows = re.findall(r"P(\d+)\s+[\d.]+%\s+[\d.]+%\s+([\d.]+)%", out)
    return [(f"P{n}", float(eq)) for n, eq in rows]


scenarios = [
    ("AA vs KK\n(preflop)", ["data/hands_aakk.txt", "-", "200000", "5", "12345"]),
    ("AKs vs QQ vs 72o\n(preflop)", ["data/hands_three.txt", "-", "200000", "5", "777"]),
    ("AA vs KK\n(Q-J-5 flop)", ["data/hands_aakk.txt", "data/board_demo.txt", "100000", "5", "999"]),
]

fig, axes = plt.subplots(1, 3, figsize=(12, 4))
colors = ["#2a9d8f", "#e76f51", "#264653", "#e9c46a"]
for ax, (title, args) in zip(axes, scenarios):
    data = run(args)
    labels = [d[0] for d in data]
    vals = [d[1] for d in data]
    bars = ax.bar(labels, vals, color=colors[: len(vals)])
    ax.set_title(title, fontsize=10)
    ax.set_ylim(0, 100)
    ax.set_ylabel("Equity % (win + tie)")
    for b, v in zip(bars, vals):
        ax.text(b.get_x() + b.get_width() / 2, v + 1.5, f"{v:.1f}%",
                ha="center", fontsize=9)

fig.suptitle("Monte Carlo poker equities (measured) — Duke Intro C capstone",
             fontsize=12)
fig.tight_layout()
out = os.path.join(ROOT, "results", "equities.png")
fig.savefig(out, dpi=110)
print("wrote", out)
