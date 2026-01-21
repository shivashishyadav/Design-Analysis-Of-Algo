"""
@file plot_results.py
@description Visualization script for Insertion Sort empirical performance data.
Generates line charts comparing average comparisons and assignments across
different dataset sizes.

Author: Shivashish Yadav
Date: 2026-01-19
"""

import pandas as pd
import matplotlib.pyplot as plt
import os

# --- Constants & Configuration ---
ROLL = "R_No_58_P1_ShivashishYadav"
RESULTS = "../results"
PLOTS = "../results/plots"

# Ensure the output directory exists before saving plots
os.makedirs(PLOTS, exist_ok=True)


def plot(file, title, out):
    """
    Reads performance data from a CSV and generates a line plot.

    Args:
        file (str): Path to the input CSV file containing 'n', 'avg_comparisons',
                    and 'avg_assignments'.
        title (str): The title to display on the chart.
        out (str): The file path where the resulting plot will be saved.
    """
    # Load dataset into a pandas DataFrame
    try:
        df = pd.read_csv(file)
    except FileNotFoundError:
        print(f"Error: The file {file} was not found.")
        return

    # Initialize a new figure
    plt.figure(figsize=(10, 6))

    # Plot average comparisons with circular markers
    plt.plot(
        df["n"],
        df["avg_comparisons"],
        marker="o",
        linestyle="-",
        label="Avg Comparisons",
    )

    # Plot average assignments with square markers
    plt.plot(
        df["n"],
        df["avg_assignments"],
        marker="s",
        linestyle="--",
        label="Avg Assignments",
    )

    # Formatting chart axes and labels
    plt.xlabel("Dataset Size (n)")
    plt.ylabel("Operations Count")
    plt.title(title)
    plt.legend()
    plt.grid(True, linestyle=":", alpha=0.7)

    # Save the plot to the specified output path and clear the memory
    plt.savefig(out)
    plt.close()


# --- Execution Block ---

# 1. Generate plot for 'Sort by Name' analysis
plot(
    f"{RESULTS}/{ROLL}_avg_name.csv",
    "Insertion Sort Performance: Sort by Name",
    f"{PLOTS}/{ROLL}_plot_name.png",
)

# 2. Generate plot for 'Sort by Age' analysis
plot(
    f"{RESULTS}/{ROLL}_avg_age.csv",
    "Insertion Sort Performance: Sort by Age",
    f"{PLOTS}/{ROLL}_plot_age.png",
)

# 3. Generate plot for 'Sort by Name then Age' analysis
plot(
    f"{RESULTS}/{ROLL}_avg_namethenage.csv",
    "Insertion Sort Performance: Sort by Name then Age",
    f"{PLOTS}/{ROLL}_plot_namethenage.png",
)

print("All plots generated successfully in: " + PLOTS)
