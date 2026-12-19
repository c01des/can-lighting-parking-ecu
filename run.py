"""Build and run the host simulation of the original firmware.

    python run.py test      build and run the firmware tests
    python run.py results   run both scenarios and draw the figures (needs matplotlib)
    python run.py clean     delete the build folder

Only needs g++ (C++17) on the PATH and the Python standard library
(plus matplotlib for "results"). Works the same on Windows, Linux and macOS.
"""
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BUILD = ROOT / "build"
CXX = shutil.which("g++") or "g++"
# -ftrivial-auto-var-init=zero: Receiver-Lighting can read a local buffer that
# was never written (see REVIEW.md). Zero-init makes the simulation repeatable.
FLAGS = ["-std=c++17", "-Wall", "-Wextra", "-O1", "-ftrivial-auto-var-init=zero", "-Isim/arduino_mock"]
MOCK = ["sim/arduino_mock/mock.cpp", "sim/nodes.cpp"]


def run(cmd):
    print("$", " ".join(str(c) for c in cmd), flush=True)
    subprocess.run(cmd, cwd=ROOT, check=True)


def build(name, main_source):
    BUILD.mkdir(exist_ok=True)
    exe = BUILD / name
    run([CXX, *FLAGS, *MOCK, main_source, "-o", exe])
    return exe


def main():
    task = sys.argv[1] if len(sys.argv) > 1 else "test"
    if task == "test":
        run([build("test_firmware", "tests/test_firmware.cpp")])
    elif task == "results":
        sim = build("simulate", "sim/simulate.cpp")
        run([sim, "lighting", "results"])
        run([sim, "parking", "results"])
        run([sys.executable, "scripts/plot_results.py"])
    elif task == "clean":
        shutil.rmtree(BUILD, ignore_errors=True)
    else:
        print(__doc__)
        return 2
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except subprocess.CalledProcessError as err:
        sys.exit(err.returncode)
