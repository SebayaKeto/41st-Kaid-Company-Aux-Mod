r"""Content gate (MEAP rule): class names removed/renamed between repo a088d7e2 (= live P26z27) and origin/main, per top-level Cfg* scope,
for the two configs the pushes change. Text-level: tracks brace depth, records 'class X' at depth 1 under each Cfg* block (depth 0)."""
import re, subprocess
R = r'C:/Users/Miran/OneDrive/Documents/GitHub/41st-Kaid-Company-Aux-Mod/41st-Kaid-Company-Aux-Mod'
def show(rev, p): return subprocess.run(['git', '-C', R, 'show', rev + ':' + p], capture_output=True).stdout.decode('utf-8', 'replace')
def classes(t):
    t = re.sub(r'/\*.*?\*/', '', t, flags=re.S); t = re.sub(r'//[^\n]*', '', t); t = re.sub(r'"[^"]*"', '""', t)
    out, depth, scope = set(), 0, None
    for m in re.finditer(r'\bclass\s+(\w+)\s*(?::\s*\w+)?\s*([{;])|[{}]', t):
        if m.group(0) == '{': depth += 1; continue
        if m.group(0) == '}':
            depth -= 1
            if depth == 0: scope = None
            continue
        name, end = m.group(1), m.group(2)
        if depth == 0 and end == '{': scope = name
        elif depth == 1 and scope and end == '{': out.add((scope, name))
        if end == '{': depth += 1
    return out
for p in ('PUBLISHED MODPACK/41st_Vehicles/Gozanti_WIP/config.cpp', 'PUBLISHED MODPACK/41st_Armor/config.cpp'):
    old, new = classes(show('a088d7e2', p)), classes(show('origin/main', p))
    print('==', p.split('/')[-2], 'old', len(old), 'new', len(new))
    print('  REMOVED:', sorted(old - new) or 'none')
    print('  added  :', sorted(new - old) or 'none')
