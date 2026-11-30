import numpy as np
import osqp
from scipy import sparse


def prediction_matrices(A: np.ndarray, B: np.ndarray, N: int) -> tuple[np.ndarray, np.ndarray]:
    # Sx: (N*nx, nx), Su: (N*nx, N*nu)
    nx = A.shape[0]
    nu = B.shape[1]
    Sx = np.zeros((N*nx, nx))
    Su = np.zeros((N*nx, N*nu))
    for r in range(N):
        Sx[r*nx:(r+1)*nx, :] = np.linalg.matrix_power(A, r+1)
        for j in range(r + 1):
            Su[r*nx:(r+1)*nx, j*nu:(j+1)*nu] = np.linalg.matrix_power(A, r-j) @ B
    return Sx, Su
    # blocco riga r = r*nx:(r+1)*nx  ↔  x_{r+1};   blocco colonna j = j*nu:(j+1)*nu  ↔  u_j
    # Sx[r] = A^(r+1);   Su[r, j] = A^(r-j) B  per j <= r


def condensed_cost(Sx: np.ndarray, Su: np.ndarray, Q: np.ndarray, R: np.ndarray,
                   P: np.ndarray, N: int) -> tuple[np.ndarray, np.ndarray]:
    # Qbar = kron(I_N, Q), poi l'ultimo blocco nx×nx diventa P;   Rbar = kron(I_N, R)
    Qbar = np.kron(np.eye(N), Q)
    nx = Sx.shape[1]
    Qbar[(N-1)*nx:N*nx, (N-1)*nx:N*nx] = P
    Rbar = np.kron(np.eye(N), R)
    # H = 2 (Suᵀ Qbar Su + Rbar),   F = 2 Suᵀ Qbar Sx
    H = 2*(Su.T @ Qbar @ Su + Rbar)
    F = 2*Su.T @ Qbar @ Sx
    return H, F

def mpc_unconstrained(H: np.ndarray, F: np.ndarray, x0: np.ndarray) -> np.ndarray:
    # U* = −H⁻¹ F x0   (np.linalg.solve, non inv)
    U_st = -np.linalg.solve(H, F @ x0)
    return U_st

def mpc_box_osqp(H: np.ndarray, F: np.ndarray, x0: np.ndarray, u_max: float) -> np.ndarray:
    # n = righe di H
    n = H.shape[0]
    # P_qp = sparse.triu(sparse.csc_matrix(H), format="csc")   ← solo il triangolo superiore
    P_qp = sparse.triu(sparse.csc_matrix(H), format="csc")
    # q = F @ x0;  A_qp = sparse.identity(n, format="csc");  l = -u_max * np.ones(n);  u = u_max * np.ones(n)
    q = F @ x0
    A_qp = sparse.identity(n, format="csc")
    l = -u_max * np.ones(n)
    u = u_max * np.ones(n)
    # prob = osqp.OSQP()
    prob = osqp.OSQP()
    # prob.setup(P_qp, q, A_qp, l, u, eps_abs=1e-9, eps_rel=1e-9, polish=False, verbose=False)
    prob.setup(P_qp, q, A_qp, l, u, eps_abs=1e-9, eps_rel=1e-9, polishing=False, verbose=False)
    # res = prob.solve()
    res = prob.solve(raise_error=False)
    # se res.info.status != "solved": raise RuntimeError("OSQP: " + res.info.status)
    if res.info.status != "solved":
            raise RuntimeError("OSQP: " + res.info.status)
    # return res.x
    return res.x

def simulate_mpc_box(A: np.ndarray, B: np.ndarray, H: np.ndarray, F: np.ndarray,
                     x0: np.ndarray, u_max: float, n_steps: int) -> tuple[np.ndarray, np.ndarray]:
    # X: (n_steps+1, nx) con X[0] = x0;  U: (n_steps,)   — solo nu = 1
    nx = A.shape[0]
    X = np.zeros((n_steps+1, nx))
    X[0] = x0
    U = np.zeros(n_steps)
    # setup UNA volta, come in mpc_box_osqp (stessi P_qp, A_qp, l, u, opzioni), con q = F @ x0
    n = H.shape[0]
    # P_qp = sparse.triu(sparse.csc_matrix(H), format="csc")   ← solo il triangolo superiore
    P_qp = sparse.triu(sparse.csc_matrix(H), format="csc")
    # q = F @ x0;  A_qp = sparse.identity(n, format="csc");  l = -u_max * np.ones(n);  u = u_max * np.ones(n)
    q = F @ x0
    A_qp = sparse.identity(n, format="csc")
    l = -u_max * np.ones(n)
    u = u_max * np.ones(n)
    # prob = osqp.OSQP()
    prob = osqp.OSQP()
    # prob.setup(P_qp, q, A_qp, l, u, eps_abs=1e-9, eps_rel=1e-9, polish=False, verbose=False)
    prob.setup(P_qp, q, A_qp, l, u, eps_abs=1e-9, eps_rel=1e-9, polishing=False, verbose=False)
    # ciclo su k: q = F @ x → prob.update(q=q) → res = prob.solve(raise_error=False) → controllo status
    #             u0 = primo elemento di res.x → U[k] = u0 → x = A @ x + B[:, 0] * u0 → X[k+1] = x
    x=x0.copy()
    
    for k in range(n_steps):
        q_new = F @ x
        prob.update(q=q_new)
        res = prob.solve(raise_error=False)
        if res.info.status != "solved":
                raise RuntimeError("OSQP: " + res.info.status)
        u0 = res.x[0]
        U[k] = u0
        x = A @ x + B[:, 0] * u0
        X[k+1] = x

    return X, U

def mpc_box_osqp_sparse(A: np.ndarray, B: np.ndarray, Q: np.ndarray, R: np.ndarray,
                        P: np.ndarray, N: int, x0: np.ndarray, u_max: float) -> np.ndarray:
    # nx, nu dalle forme di B
    # P_qp = 2 * block_diag([kron(eye(N), Q), P, kron(eye(N), R)]) → poi sparse.triu(..., format="csc")
    # q = zeri, lunghezza (N+1)*nx + N*nu
    # Ax = kron(eye(N+1), -eye(nx)) + kron(eye(N+1, k=-1), A)
    # Bu = kron(vstack([csc_matrix((1, N)), eye(N)]), B)
    # Aeq = hstack([Ax, Bu]);  leq = hstack([-x0, zeros(N*nx)])
    # Aineq = hstack([csc_matrix((N*nu, (N+1)*nx)), eye(N*nu)])
    # A_qp = vstack([Aeq, Aineq], format="csc")
    # l = hstack([leq, -u_max * ones(N*nu)]);  u = hstack([leq, u_max * ones(N*nu)])
    # stesse opzioni OSQP di mpc_box_osqp, solve, controllo status
    # restituisci SOLO la parte u di res.x: dall'indice (N+1)*nx in poi
    nx = B.shape[0]
    nu = B.shape[1]
    P_qp = 2 * sparse.block_diag([sparse.kron(sparse.eye(N), Q), P, sparse.kron(sparse.eye(N), R)])
    P_qp = sparse.triu(sparse.csc_matrix(P_qp), format="csc")
    q = np.zeros(((N+1)*nx + N*nu))
    Ax = sparse.kron(sparse.eye(N+1), -sparse.eye(nx)) + sparse.kron(sparse.eye(N+1, k=-1), A)
    Bu = sparse.kron(sparse.vstack([sparse.csc_matrix((1, N)), sparse.eye(N)]), B)
    Aeq = sparse.hstack([Ax, Bu])
    Aineq = sparse.hstack([sparse.csc_matrix((N*nu, (N+1)*nx)), sparse.eye(N*nu)])
    A_qp = sparse.vstack([Aeq, Aineq], format="csc")
    leq = np.hstack([-x0, np.zeros(N*nx)])
    l = np.hstack([leq, -u_max * np.ones(N*nu)])
    u = np.hstack([leq, u_max * np.ones(N*nu)])
    prob = osqp.OSQP()
    # prob.setup(P_qp, q, A_qp, l, u, eps_abs=1e-9, eps_rel=1e-9, polish=False, verbose=False)
    prob.setup(P_qp, q, A_qp, l, u, eps_abs=1e-9, eps_rel=1e-9, polishing=False, verbose=False)
    # ciclo su k: q = F @ x → prob.update(q=q) → res = prob.solve(raise_error=False) → controllo status
    #             u0 = primo elemento di res.x → U[k] = u0 → x = A @ x + B[:, 0] * u0 → X[k+1] = x
    res = prob.solve(raise_error=False)
    if res.info.status != "solved":
        raise RuntimeError("OSQP: " + res.info.status)
    return res.x[(N+1)*nx :]
