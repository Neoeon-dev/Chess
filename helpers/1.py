from pathlib import Path
import numpy as np

file_path = Path("output.txt")
output = file_path.read_text()
target_line = 5

with file_path.open("r") as file:
    for current_line_num, line in enumerate(file, start=1):
        if current_line_num == target_line:
            break

total_5 = line.split()

target_line = 6
with file_path.open("r") as file:
    for current_line_num, line in enumerate(file, start=1):
        if current_line_num == target_line:
            break

total_6 = line.split()

if len(total_5) != len(total_6):
    print("failure")

print("success")

cool = 0

x = np.array([int(cool) for cool in total_5])
y = np.array([int(cool) for cool in total_6])

print(np.max(y), x[np.argmax(y)])
print(np.min(y), x[np.argmin(y)])