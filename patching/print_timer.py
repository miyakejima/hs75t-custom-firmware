import re

c_path = r'<path-to-file>'
with open(c_path, 'r', encoding='utf-8') as f:
    lines = f.readlines()

start = 0
for i, line in enumerate(lines):
    if 'FUN_00004824' in line:
        start = i
        break

if start > 0:
    for i in range(start, start + 100):
        print(lines[i].rstrip())

