#!/usr/bin/env python3
# metadata allows us to check package versions without importing them
from importlib import metadata
import sys

# Dictionary mapping package names to their status description
PACKAGE_INFO: dict[str, str] = {
    "pandas": "Data manipulation ready",
    "numpy": "Numerical computation ready",
    "matplotlib": "Visualization ready",
}


def check_dependencies() -> bool:
    # Checks if all required packages are present in environment
    all_installed = True
    for pkg, label in PACKAGE_INFO.items():
        try:
            version = metadata.version(pkg)
            print(f"[OK] {pkg} ({version}) - {label}")
        except metadata.PackageNotFoundError:
            print(f"[MISSING] {pkg} - install this package first")
            all_installed = False
    return all_installed


def show_install_instructions() -> None:
    # Prints instructions for both pip and Poetry package managers
    print("\nTo install missing dependencies:")
    print("pip:    pip install -r requirements.txt")
    print("Poetry: poetry install\n")


def run_analysis() -> None:
    # Heavy imports inside function prevent crash before check_deps
    import matplotlib.pyplot as plt
    import numpy as np
    import pandas as pd

    print("\nAnalyzing Matrix data...")
    print("Processing 1000 data points...")

    # Labels for the X-axis of our bar chart
    clubs = ["FC Bayern", "Dortmund", "Leverkusen", "Stuttgart", "RB Leipzig"]

    # Subject requires NumPy to calculate numerical dataset dynamically
    base_titles = np.array([33, 5, 1, 3, 0])
    # Generate 5 random integers (0-2) to simulate data variation
    extra_titles = np.random.randint(0, 3, size=len(clubs))
    # Element-wise array addition via NumPy: base + random bonus
    total_titles = base_titles + extra_titles

    # Pandas turns NumPy raw math into an Excel-like structured table
    df = pd.DataFrame({"Titles": total_titles}, index=clubs)

    print("Generating visualization...")
    # Matplotlib sets canvas size: 8 inches wide, 5 inches high
    plt.figure(figsize=(8, 5))
    # Draws vertical bars: X-axis = clubs, Y-axis = calculated titles
    plt.bar(df.index, df["Titles"], color="crimson")
    plt.title("Bundesliga Titles (Matrix Simulation)")
    plt.xlabel("Clubs")
    plt.ylabel("Number of Titles")
    # Auto-adjusts padding so labels and text are not cut off
    plt.tight_layout()

    # Save visual output to disk and close canvas memory cleanly
    plt.savefig("matrix_analysis.png")
    plt.close()

    print("Analysis complete!")
    print("Results saved to: matrix_analysis.png")


def main() -> None:
    print("LOADING STATUS: Loading programs...\n")
    print("Checking dependencies:")

    if not check_dependencies():
        show_install_instructions()
        sys.exit(1)

    run_analysis()

# PIP METHOD:
# 1. python3 -m venv matrix_env
# 2. source matrix_env/bin/activate
# 3. pip install -r requirements.txt
# 4. python loading.py
# 5. deactivate
#
# POETRY METHOD:
# 1. poetry install
# 2. poetry run python loading.py


if __name__ == "__main__":
    main()
