import time

import numpy as np

from ccref.discretize import zoh
from ccref.models import cart_pole_upright
from ccref.lqr import dlqr
from ccref.mpc import prediction_matrices, condensed_cost, mpc_box_osqp, mpc_box_osqp_sparse

# x0, d, Q, R, P, K: come in bench_mpc_py.py
x0 = np.array([0.0, 0.0, 0.1, 0.0])
d = zoh(cart_pole_upright(), 0.02)
Q = np.diag([1.0, 1.0, 10.0, 1.0])
R = np.array([[0.1]])
P, K = dlqr(d.A, d.B, Q, R)

for N in (20, 40, 60, 80):
    # Sx, Su → H, F
    Sx, Su = prediction_matrices(d.A, d.B, N)
    H, F = condensed_cost(Sx, Su, Q, R, P, N)
    # stampa N e np.linalg.cond(H)
    print(N, np.linalg.cond(H))
    # SPARSO: 1 chiamata a vuoto di mpc_box_osqp_sparse(d.A, d.B, Q, R, P, N, x0, 2.0)
    mpc_box_osqp_sparse(d.A, d.B, Q, R, P, N, x0, 2.0)
    
    #         poi t0, 20 chiamate in un for (salva il risultato in U_s), dt
    t0 = time.perf_counter()
    #         stampa il tempo per chiamata in µs
    for _ in range(20):
        U_s = mpc_box_osqp_sparse(d.A, d.B, Q, R, P, N, x0, 2.0)    
    dt = time.perf_counter() - t0

    print('sparso', dt / 20 * 1e6)
    # CONDENSATO: lo stesso con mpc_box_osqp(H, F, x0, 2.0), risultato in U_c

    mpc_box_osqp(H, F, x0, 2.0)

    t0 = time.perf_counter()

    for _ in range(20):
        U_c = mpc_box_osqp(H, F, x0, 2.0)
    dt = time.perf_counter() - t0

    print('condensato', dt / 20 * 1e6)
    # stampa np.max(np.abs(U_c - U_s))

    print('diff', np.max(np.abs(U_c - U_s)))
