import numpy as np

A = [
    [-50, -40, -30, -30],
    [-40, -20, 0, 0],
    [-30, 0, +10, +15],
    [-30, +5, +15, +20]
]

A = np.array(A)

B = np.fliplr(A)  # Horizontal mirror
A = np.hstack((A, B))
B = np.flipud(A)  # Vertical mirror
A = np.vstack((A, B))

print(A)

for i in range(len(A)):
    for j in range(len(A[0])):
        print(A[i][j], end=", ")
    print()