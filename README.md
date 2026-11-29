# control-core

![CI](https://github.com/francescolandolfo01-cmd/control-core/actions/workflows/ci.yml/badge.svg?branch=main)

Header-only **C++17 / Eigen** building blocks for model-based control and state estimation,
unit-tested with GoogleTest and checked against analytic results and independent
**Python (NumPy/SciPy) reference implementations**.

The goal is a small, well-tested core of the algorithms I use in control work (LQR, Kalman filtering,
extended state observers, MPC), written the way they would run inside a real-time control loop:
fixed-size matrices, no dynamic allocation in the step functions, explicit discretisation.

> Work in progress: modules are added incrementally, each with tests and CI.

## Modules

| Module | File | What it does | Tested by |
|---|---|---|---|
| First-order system (ZOH) | `first_order_zoh.h` | Exact ZOH discretisation of `K/(τs+1)` | Analytic coefficients and step response |
| State-space model | `state_space.h` | Continuous LTI model, exact ZOH discretisation via matrix exponential, simulation | Double integrator by hand, SciPy ZOH, analytic step response |
| RK4 integrator | `rk4.h` | Fixed-step Runge–Kutta 4 for nonlinear `ẋ = f(x, u)` with ZOH input | Analytic decay, 4th-order convergence, exact ZOH on LTI systems |
| Cart-pole model | `cart_pole.h` | Nonlinear dynamics and upright linearisation | Equilibria, linearisation vs. finite differences, energy conservation with RK4 |
| Discrete LQR | `dlqr.h` | Riccati iteration for the infinite-horizon gain `K` and cost matrix `P` | SciPy `solve_discrete_are`, DARE residual, stabilisation of the nonlinear cart-pole |
| Kalman filter | `kalman.h` | Linear discrete KF, predict/update with Joseph-form covariance update | Hand-computed step, scalar steady state (golden ratio), SciPy dual DARE on the cart-pole |
| LESO | `leso.h` | Discrete linear extended state observer for `ẍ = d + b0·u` (bandwidth parametrisation, triple pole at `e^(−ω0·Ts)`) | Closed-form gains vs. Ackermann, triple pole of the error dynamics, constant-disturbance estimation |
| MPC (Python) | `python/ccref/mpc.py` | Condensed linear MPC: prediction matrices, quadratic cost with terminal LQR weight, unconstrained solution and box-constrained QP with OSQP | Prediction vs. simulation, first input = LQR, OSQP vs. unconstrained solution, active box constraints |

Python bindings (pybind11) expose the C++ `dlqr` to Python so the same tests can compare
C++ and Python results directly (`python/bindings/bind_dlqr.cpp`).

## Repository layout

```
include/control_core/   C++17 header-only library (Eigen 3.4)
tests/                  GoogleTest unit tests (built with -Wall -Wextra -Wpedantic -Werror)
python/ccref/           Python reference implementations (NumPy/SciPy/OSQP)
python/bindings/        pybind11 bindings
tests_py/               pytest tests (Python references and C++ bindings)
tools/                  Scripts that generate reference values for the C++ tests
.github/workflows/      CI: build and run all tests on every push and pull request
```

## Build and test (C++)

Requirements: CMake ≥ 3.22, a C++17 compiler, Eigen 3.4 (GoogleTest is fetched automatically).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

## Python references and tests

```bash
pip install -e ".[test]"
pytest
```

To build the C++ bindings as well:

```bash
cmake -S . -B build -DCONTROL_CORE_BUILD_PYTHON=ON
cmake --build build -j
```

## Roadmap

- C++ implementation of the condensed MPC with box constraints
- ROS 2 node wrapping the controllers and observers
- Examples: LQR + Kalman and MPC + LESO on the cart-pole

## License

BSD-3-Clause
