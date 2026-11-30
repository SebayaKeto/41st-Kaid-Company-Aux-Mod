"""Offline pick of straight water crossings on Suddra (drop2 heights, 4 m cells, row 0 = south). Each: >=40 m dry (>= +0.5 m) run-in,
water span 40-140 m, max depth in band, >=40 m dry run-out. Rows/cols every 64 m. Output crossings.json (engine re-profiles each)."""
import numpy as np, json, random
H = np.load(r'C:/Suddra/handoff_kernel_drop2_20261124/suddra_height_cm.npz')['height_cm'] / 100.0
BANDS = {'W1': (0.55, 0.75), 'W2': (0.76, 0.95), 'D1': (1.30, 1.90)}
found = {k: [] for k in BANDS}
def scan(line, mk):
    n = len(line); dry = line >= 0.2; i = 0
    while i < n - 60:
        if dry[i:i+10].all() and not dry[i+10]:
            j = i + 10
            while j < n and not dry[j]: j += 1
            if j + 10 <= n and dry[j:j+10].all():
                span = j - (i + 10)
                if 10 <= span <= 35 and (line[i+10:j] < 0.05).all():
                    d = -line[i+10:j].min()
                    for k, (lo, hi) in BANDS.items():
                        if lo <= d <= hi: found[k].append(mk(i, j + 10, d, span * 4))
            i = j
        else: i += 1
for r in range(200, 3900, 4):
    scan(H[r, :], lambda a, b, d, s, r=r: {'start': [4*a, 4*r], 'end': [4*(b-1), 4*r], 'max_depth': round(float(d), 2), 'water_m': s})
for c in range(200, 3900, 4):
    scan(H[:, c], lambda a, b, d, s, c=c: {'start': [4*c, 4*a], 'end': [4*c, 4*(b-1)], 'max_depth': round(float(d), 2), 'water_m': s})
random.seed(29)
out = {k: random.sample(v, min(8, len(v))) for k, v in found.items()}
print({k: len(v) for k, v in found.items()})
json.dump(out, open('crossings.json', 'w'), indent=1)
for k, v in out.items(): print(k, v[:2])
