import numpy as np

x = np.array([
    0,
    50,
    30,
    20,
    10,    
    5,
    0,
    0,
], )

y = np.flip(x)

for i in x:
    for j in range(8):
        print(i, end=", ")
    print()

print()

for i in y:
    for j in range(8):
        print(i, end=", ")
    print()

