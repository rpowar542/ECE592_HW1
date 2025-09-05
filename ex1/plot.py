import pandas as pd
import matplotlib.pyplot as plt

# Load CSV
df = pd.read_csv("ex1.csv")

# Extract columns
full_hit = df['hit']
l3_hit = df['hit_llc']
full_miss = df['miss']

# ---- Calculate means ----
mean_full_hit = full_hit.mean()
mean_l3_hit = l3_hit.mean()
mean_full_miss = full_miss.mean()

# ---- Plot histogram ----
plt.figure(figsize=(10,6))

#plt.hist(full_hit, bins=2000, alpha=0.5, color='yellow',
#         label=f'Hit', edgecolor='black')
#plt.hist(l3_hit, bins=2000, alpha=0.5, color='red',
#         label=f'LLC Hit', edgecolor='black')
#plt.hist(full_miss, bins=2000, alpha=0.5, color='orange',
#         label=f'Miss', edgecolor='black')

plt.hist(full_hit, bins=2000, alpha=0.5, color='yellow',
         label=f'Hit', edgecolor='black', orientation='horizontal')
plt.hist(l3_hit, bins=2000, alpha=0.5, color='red',
         label=f'LLC Hit', edgecolor='black', orientation='horizontal')
plt.hist(full_miss, bins=2000, alpha=0.5, color='orange',
         label=f'Miss', edgecolor='black', orientation='horizontal')
         
plt.xlabel("Number of Observations")
plt.ylabel("Time (CPU Cycles)")
plt.title("Cache Hit and Miss Latencies")
plt.legend()
plt.grid(True, alpha=0.3)

plt.ylim(0, 800)

plt.tight_layout()
plt.savefig("ex1_graph.png")
plt.show()