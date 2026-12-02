#include <chrono>
#include <iostream>
#include <control_core/cart_pole.h>
#include <control_core/state_space.h>
#include <control_core/dlqr.h>
#include <control_core/mpc_condensed.h>
#include <control_core/mpc_osqp.h>

// classe Timer di learncpp 18.4 (copiala dalla lezione)
class Timer
{
private:
    // Type aliases to make accessing nested type easier
    using Clock = std::chrono::steady_clock;
    using Second = std::chrono::duration<double, std::ratio<1> >;

    std::chrono::time_point<Clock> m_beg{ Clock::now() };

public:

    void reset()
    {
        m_beg = Clock::now();
    }

    double elapsed() const
    {
        return std::chrono::duration_cast<Second>(Clock::now() - m_beg).count();
    }
};

// setupCartPole: copiala da tests/test_mpc_osqp.cpp
void setupCartPole(Eigen::Matrix<double, 4, 4>& Ad,
                   Eigen::Matrix<double, 4, 1>& Bd,
                   Eigen::Matrix<double, 4, 4>& Q,
                   Eigen::Matrix<double, 1, 1>& R)
{
    control_core::CartPoleParams p{};
    Eigen::Matrix<double, 4, 4> A;
    Eigen::Matrix<double, 4, 1> B;
    control_core::cartPoleLinearUpright(p, A, B);
    control_core::StateSpace<4, 1> ss(A, B, 0.02, Eigen::Matrix<double, 4, 1>::Zero());    // cartPoleLinearUpright → S>
    Ad = ss.Ad();
    Bd = ss.Bd();
    Q = Eigen::Matrix<double, 4, 4>::Zero();
    Q(0,0) = 1.0;
    Q(1,1) = 1.0;
    Q(2,2) = 10.0;
    Q(3,3) = 1.0;
    R << 0.1;    // Q e R come nel main di prova (si ASSEGNANO: sono parametri &)
}

template <int N>
void bench()
{
    // Ad, Bd, Q, R + setupCartPole;  P, K + dlqr<4, 1>(…)
    Eigen::Matrix<double, 4, 4> Ad;
    Eigen::Matrix<double, 4, 1> Bd;
    Eigen::Matrix<double, 4, 4> Q;
    Eigen::Matrix<double, 1, 1> R;
    setupCartPole(Ad, Bd, Q, R);

    Eigen::Matrix<double, 4, 4> P;
    Eigen::Matrix<double, 1, 4> K;

    bool ok = control_core::dlqr<4, 1>(Ad, Bd, Q, R, 100000, 1e-12, P, K);
    //   se dlqr fallisce: stampa un messaggio e return
    if(!ok) {
        std::cout << "ERRORE" << '\n';
        return;
        }
    // mpc: CondensedMpc<4, 1, N>;   qp: BoxQpOsqp<N>(mpc.H(), 2.0)
    control_core::CondensedMpc<4, 1, N> mpc(Ad, Bd, Q, R, P);
    Eigen::Matrix<double, 4, 1> x0 = Eigen::Matrix<double, 4, 1>::Zero();
    x0 << 0.0, 0.0, 0.1, 0.0;
    //   mpc: CondensedMpc<4, 1, 20>;  x0 = (0, 0, 0.1, 0)  → tipo Eigen::Matrix<double, 4, 1>
    // control_core::BoxQpOsqp<20> qp(mpc.H(), 10.0);
    control_core::BoxQpOsqp<N> qp(mpc.H(), 2.0);
    // x = (0, 0, 0.1, 0);  q (N×1);  double somma{0.0};  double massimo{0.0};  Timer t;
    Eigen::Matrix<double, N, 1> q = Eigen::Matrix<double, N, 1>::Zero();
    double somma{0.0};
    double massimo{0.0};
    Timer t;
    Eigen::Matrix<double, 4, 1> x{x0};
    // ciclo 250 passi:
    for(int k{0}; k<250; ++k)
    {
        q = mpc.F()*x;
        t.reset();
        bool ok_k = qp.solve(q);
        double dt = t.elapsed();
        if(!ok_k) {
            std::cout << "ERRORE" << '\n';
            return;
            }
        somma += dt;
        if(dt > massimo)
            massimo = dt;
        double u{ qp.solution()(0) };
        x = Ad*x + Bd*u;
    }
    //   q = F x
    //   t.reset();  bool ok_k = qp.solve(q);  double dt = t.elapsed();   ← misura SOLO solve
    //   se !ok_k: stampa un messaggio e return
    //   somma += dt;  se dt > massimo → massimo = dt
    //   u = qp.solution()(0);  x = Ad x + Bd u

    // stampa: N, media in µs (somma / 250 · 1e6), massimo in µs
    std::cout << N << ' ' << somma*1e6/(250) << ' ' << massimo*1e6 << '\n';
}

int main()
{
    bench<20>();
    bench<30>();
    return 0;
}
