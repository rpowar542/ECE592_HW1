import pandas as pd
import matplotlib.pyplot as plt
import sys

def analyze_wakeup_latency(csv_filename='ex5.csv'):
    """
    Reads timing data and plots the distribution of latency
    before and after a sleep period, filtering outliers.
    """
    # --- Load the Data ---
    try:
        data = pd.read_csv(csv_filename)
        if 'before_delay' not in data.columns or 'after_delay' not in data.columns:
            print(f"Error: CSV file must contain 'before_delay' and 'after_delay' columns.")
            return
    except FileNotFoundError:
        print(f"Error: The file '{csv_filename}' was not found.")
        return

    # --- Filter Outliers for Visualization (Mean +/- 2 SD) ---
    mean = data['before_delay'].mean()
    std = data['before_delay'].std()
    lower_bound = mean - (2 * std)
    upper_bound = mean + (2 * std)

    filtered_data = data[(data['before_delay'] >= lower_bound) & (data['before_delay'] <= upper_bound) &
                         (data['after_delay'] >= lower_bound) & (data['after_delay'] <= upper_bound)]

    # --- Calculate and Print Statistics on FILTERED data ---
    before_stats = filtered_data['before_delay'].describe()
    after_stats = filtered_data['after_delay'].describe()

    # --- Create Plots using FILTERED data ---
    figsize=(15, 6)

    # Plot 1: Histogram (drawn on the first subplot, ax1)
    plt.hist(filtered_data['before_delay'], bins=50, alpha=0.75, label='Before Delay', orientation='horizontal')
    plt.hist(filtered_data['after_delay'], bins=50, alpha=0.75, label='After Delay', orientation='horizontal')
    plt.title('AVX2 Multiplication Operation Latency With Delay')
    plt.xlabel('Number of Observations')
    plt.ylabel('Time (CPU Cycles)')
    plt.legend()
    plt.grid(True, linestyle='--', alpha=0.6)

    # --- Save and Show the Plot ---
    output_filename = "ex5_graph.png"
    plt.savefig(output_filename, dpi=300)
    plt.show()


if __name__ == "__main__":
    analyze_wakeup_latency()
