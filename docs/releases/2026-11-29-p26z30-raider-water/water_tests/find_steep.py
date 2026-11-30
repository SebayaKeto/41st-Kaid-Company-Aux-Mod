"""Steep-bank water crossings on Suddra (drop2 heights + masks). Dry run-in (>= +0.2 m, 40 m), water 30-120 m deep 0.5-1.6 m,
exit bank: ground rises >= 1.0 m within 12 m of the waterline (slope >= ~5 deg), then dry run-out. Prefer crater ponds."""
import numpy as np, json, random
H = np.load(r'C:/Suddra/handoff_kernel_drop2_20261124/suddra_height_cm.npz')['height_cm'] / 100.0
M = np.load(r'C:/Suddra/handoff_kernel_drop2_20261124/suddra_masks.npz'); crater = M['crater'].astype(bool)
out = []
def scan(line, cr, mk):
    n = len(line); dry = line >= 0.2; i = 0
    while i < n - 50:
        if dry[i:i+10].all() and not dry[i+10]:
            j = i + 10
            while j < n and not dry[j]: j += 1
            if j + 10 <= n and dry[j:j+10].all():
                span = j - (i + 10); d = -line[i+10:j].min()
                rise_out = line[min(j+3, n-1)] - line[j-1]; rise_in = line[i+9-3] - line[i+10]
                if 8 <= span <= 30 and 0.5 <= d <= 1.6 and (rise_out >= 1.0 or rise_in >= 1.0):
                    out.append(mk(i, j + 10, d, span * 4, float(max(rise_out, rise_in)), bool(cr[i:j+10].any())))
            i = j
        else: i += 1
for r in range(200, 3900, 4):
    scan(H[r, :], crater[r, :], lambda a, b, d, s, rr, c, r=r: {'start': [4*a, 4*r], 'end': [4*(b-1), 4*r], 'max_depth': round(float(d), 2), 'water_m': s, 'bank_rise_12m': round(rr, 2), 'crater': c})
for c in range(200, 3900, 4):
    scan(H[:, c], crater[:, c], lambda a, b, d, s, rr, cc, c=c: {'start': [4*c, 4*a], 'end': [4*c, 4*(b-1)], 'max_depth': round(float(d), 2), 'water_m': s, 'bank_rise_12m': round(rr, 2), 'crater': cc})
cr = [x for x in out if x['crater']]; ot = [x for x in out if not x['crater']]
print('crossings', len(out), 'crater', len(cr))
random.seed(7)
pick = {'S1': sorted(cr, key=lambda x: -x['bank_rise_12m'])[:8], 'S2': random.sample(ot, min(8, len(ot)))}
json.dump(pick, open('crossings_steep.json', 'w'), indent=1)
for k, v in pick.items(): print(k, v[:3])
