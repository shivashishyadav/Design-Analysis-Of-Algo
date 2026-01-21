"""
@file generate_datasets.py
@description Data generation script for empirical analysis of sorting algorithms.
Produces 100 CSV files categorized by size (n) and instance number.

Author: Shivashish Yadav
Date: 2026-01-21
"""

import csv
import os
import random
import shutil

# --- Configuration & Constants ---
ROLL = "R_No_58_P1_ShivashishYadav"
DATASET_DIR = "../datasets"

# Pool of names to be sampled randomly
NAMES = [
    "Shivashish", "Anshika", "Pankaj", "Vikas", "Arun", 
    "Reena", "Reeta", "Iradri", "Abhinav", "Hardik", 
    "Geeta", "Rohit", "Amit", "Neha", "Kirti",
]

# Pool of ages (floating point) to be sampled randomly
AGES = [
    18.2, 19.5, 21.3, 22.8, 25.4, 27.6, 29.9, 
    32.1, 35.7, 40.2, 45.6, 50.1, 55.3, 58.9,
]

# --- Directory Setup ---
# Refresh the datasets directory: remove if exists, then create new
if os.path.exists(DATASET_DIR):
    shutil.rmtree(DATASET_DIR)
os.makedirs(DATASET_DIR)

# --- Generation Logic ---

# Outer loop: Iterates through dataset sizes n = 10, 20, ..., 100
for n in range(10, 101, 10):
    
    # Inner loop: Generates 10 independent random instances for each size n
    for inst in range(1, 11):
        # Construct filename based on naming convention
        file = f"{ROLL}_dataset_n{n}_instance_{inst}.csv"
        path = os.path.join(DATASET_DIR, file)

        # Open file for writing
        with open(path, "w", newline="") as f:
            writer = csv.writer(f)
            
            # Write CSV header row
            writer.writerow(["name", "age"])
            
            # Generate 'n' random person records
            for _ in range(n):
                # random.choice picks one element from the list with replacement
                writer.writerow([random.choice(NAMES), random.choice(AGES)])

print(f"100 datasets generated successfully in: {DATASET_DIR}")