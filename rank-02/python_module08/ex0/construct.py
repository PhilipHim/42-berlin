#!/usr/bin/env python3
# os module: authorized for path operations like extracting folder names
import os
# site module: authorized for inspecting Python package locations
import site
# sys module: authorized for checking interpreter prefixes and paths
import sys


def main() -> None:
    # Core check: sys.prefix changes inside a venv, sys.base_prefix does not.
    # If they are equal, we are in the global system environment.
    # sys.base_prefix points to the absolute path of the global Python inst.
    # sys.prefix points to the currently active environment path.
    is_venv = sys.prefix != sys.base_prefix

    if not is_venv:
        # Scenario 1: Outside virtual environment
        print()
        print("MATRIX STATUS: You're still plugged in")
        print()
        print(f"Current Python: {sys.executable}")
        print("Virtual Environment: None detected")
        print()
        print("WARNING: You're in the global environment!")
        print("The machines can see everything you install.")
        print()
        print("To enter the construct, run:")
        print("python -m venv matrix_env")
        print("source matrix_env/bin/activate # On Unix")
        print("matrix_env\\Scripts\\activate # On Windows")
        print()
        print("Then run this program again.")
    else:
        # Scenario 2: Inside virtual environment
        # os.path.basename safely gets the folder name (e.g., 'matrix_env')
        env_name = os.path.basename(sys.prefix)

        # site.getsitepackages() gets the isolated site-packages directory
        pkg_path = site.getsitepackages()[0]
        print()
        print("MATRIX STATUS: Welcome to the construct")
        print()
        print(f"Current Python: {sys.executable}")
        print(f"Virtual Environment: {env_name}")
        print(f"Environment Path: {sys.prefix}")
        print()
        print("SUCCESS: You're in an isolated environment!")
        print("Safe to install packages without affecting")
        print("the global system.")
        print()
        print("Package installation path:")
        print(pkg_path)


if __name__ == "__main__":
    main()
