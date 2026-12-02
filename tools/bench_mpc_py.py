import time

import numpy as np

from ccref.discretize import zoh
from ccref.models import cart_pole_upright
from ccref.lqr import dlqr
from ccref.mpc import prediction_matrices, condensed_cost, simulate_mpc_box

# d, Q, R, P, K: come _cart_pole_mpc in tests_py/test_mpc.py
x0 = np.array([0.0, 0.0, 0.1, 0.0])
d = zoh(cart_pole_upright(), 0.02)
Q = np.diag([1.0, 1.0, 10.0, 1.0])
R = np.array([[0.1]])
P, K = dlqr(d.A, d.B, Q, R)

for N in (20, 30):
    # Sx, Su → H, F
    Sx, Su = prediction_matrices(d.A, d.B, N)
    H, F = condensed_cost(Sx, Su, Q, R, P, N)
    simulate_mpc_box(d.A, d.B, H, F, x0, 2.0, 250)
    # una chiamata a vuoto: simulate_mpc_box(d.A, d.B, H, F, x0, 2.0, 250)
    # t0 = time.perf_counter()
    t0 = time.perf_counter()
    # stessa chiamata
    simulate_mpc_box(d.A, d.B, H, F, x0, 2.0, 250)
    # dt = time.perf_counter() - t0
    dt = time.perf_counter() - t0
    # stampa N e il tempo per passo in µs  (dt / 250 · 1e6)
    print(N, dt*1e6/250)
