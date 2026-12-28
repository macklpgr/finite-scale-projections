"""Numerical values of lambda_m and G(L), in double precision. Python 3, no packages."""
from math import acos, ceil, log, sqrt


def integral(k, s):
    """The integral of (1-t^2)^(k/2) for t from s to 1."""
    if k == 0:
        return 1 - s
    if k == 1:
        return (acos(s) - s * sqrt(1 - s * s)) / 2
    return (k * integral(k - 2, s) - s * (1 - s * s) ** (k / 2)) / (k + 1)


def lam(m):
    return 1.5 * integral(m - 1, .5) / integral(m - 1, 0)


def G(L):
    return min(-log(lam(m)) / min(m, L) for m in range(1, ceil(L) + 1))


for m in range(1, 9):
    print(f'lambda_{m} = {lam(m):.6f}   -log(lambda_{m})/{m} = {-log(lam(m)) / m:.6f}')
for L in (.5, 1, 1.5, 2, 3, 4, 6, 10, 20, 40):
    print(f'G({L}) = {G(L):.6f}')
print(f'log(4/3)/2 = {log(4 / 3) / 2:.6f}')
assert abs(lam(1) - 3 / 4) < 1e-12 and abs(lam(3) - 15 / 32) < 1e-12
assert all(-log(lam(m + 1)) / (m + 1) < -log(lam(m)) / m for m in range(1, 200))
