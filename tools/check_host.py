#!/usr/bin/env python3
"""Run available source/logic checks without installing dependencies."""
from pathlib import Path
import os
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]

def run(args):
    subprocess.run(args,cwd=ROOT,check=True)

def main():
    compiler=shutil.which(os.environ.get("CXX","c++"))
    node=shutil.which("node")
    if not compiler or not node:
        raise SystemExit("Bestaande C++-compiler en Node zijn nodig voor de hostchecks. Er wordt niets geinstalleerd.")
    with tempfile.TemporaryDirectory(prefix="mr-rpg-host-") as temporary:
        for name,sources in [
            ("physical_core",["src/physical_core.cpp","test/physical_core_test.cpp"]),
            ("calibration_store",["src/physical_core.cpp","src/calibration_store.cpp","test/calibration_store_test.cpp"]),
            ("tile_corrections",["src/tile_corrections.cpp","test/tile_corrections_test.cpp"]),
            ("board_corrections",["src/physical_core.cpp","src/tile_corrections.cpp","src/board_service.cpp","test/board_corrections_test.cpp"]),
        ]:
            binary=str(Path(temporary)/name)
            run([compiler,"-std=c++11","-Wall","-Wextra","-Werror","-Itest/support","-Iinclude",*sources,"-o",binary])
            run([binary])
    run([node,"--check","phone-ui/board.js"])
    print("Hostchecks geslaagd. Dit is geen ESP32-build of fysieke bordtest.")

if __name__=="__main__": main()
