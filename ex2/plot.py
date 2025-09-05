import pandas as pd
import matplotlib.pyplot as plt
import sys

def analyze_avx2_timing_filtered(csv_filename='ex2.csv'):
    # --- 1. Load the Data ---
    try:
        data = pd.read_csv(csv_filename)
        if 'avx2_timing' not in data.columns:
            sys.exit(1)
    except FileNotFoundError:
        print(f"Error: The file '{csv_filename}' was not found.")
        sys.exit(1)

    # --- 2. Calculate Statistical Bounds for Filtering ---
    mean = data['avx2_timing'].mean()
    std = data['avx2_timing'].std()
    lower_bound = mean - std
    upper_bound = mean + std

    # --- 3. Apply the Filter ---
    filtered_data = data[(data['avx2_timing'] >= lower_bound) & (data['avx2_timing'] <= upper_bound)]

    # --- 4. Create Plot using FILTERED Data (Horizontal Histogram) ---
    plt.figure(figsize=(10, 6))
    
    plt.hist(filtered_data['avx2_timing'], bins=50, alpha=0.75,
             label='AVX2 Multiply', orientation='horizontal')
    
    plt.title('Distribution Of AVX2 Multiplication Operation')
    plt.ylabel('Time (CPU Cycles)')            # bins now along y-axis
    plt.xlabel('Number of Observations')   # counts now along x-axis
    plt.legend()
    plt.grid(True, linestyle='--', alpha=0.6)

    # --- 5. Save and Show the Plot ---
    output_filename = 'avx2_timing.png'
    plt.savefig(output_filename, dpi=300)
    plt.show()


if __name__ == "__main__":
    analyze_avx2_timing_filtered()
