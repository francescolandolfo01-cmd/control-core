#include <gtest/gtest.h>
#include <control_core/cart_pole.h>
#include <control_core/state_space.h>
#include <control_core/dlqr.h>
#include <control_core/rk4.h>
#include <control_core/mpc_condensed.h>
#include <control_core/mpc_osqp.h>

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
    // i 4 elementi diagonali di Q: 1, 1, 10, 1
    // R = 0.1 con <<
    R << 0.1;    // Q e R come nel main di prova (si ASSEGNANO: sono parametri &)
}

TEST(BoxQpOsqp, LooseBoundMatchesUnconstrained)
{
    // setup identico al primo test di test_mpc_condensed:
    //   Ad, Bd, Q, R + setupCartPole;  P, K + dlqr<4, 1>(…);  ASSERT_TRUE(ok)
    Eigen::Matrix<double, 4, 4> Ad;
    Eigen::Matrix<double, 4, 1> Bd;
    Eigen::Matrix<double, 4, 4> Q;
    Eigen::Matrix<double, 1, 1> R;
    setupCartPole(Ad, Bd, Q, R);

    Eigen::Matrix<double, 4, 4> P;
    Eigen::Matrix<double, 1, 4> K;

    bool ok = control_core::dlqr<4, 1>(Ad, Bd, Q, R, 100000, 1e-12, P, K);
    ASSERT_TRUE(ok);
    control_core::CondensedMpc<4, 1, 20> mpc(Ad, Bd, Q, R, P);
    Eigen::Matrix<double, 4, 1> x0 = Eigen::Matrix<double, 1, 4>::Zero();
    x0 << 0.0, 0.0, 0.1, 0.0;
    //   mpc: CondensedMpc<4, 1, 20>;  x0 = (0, 0, 0.1, 0)  → tipo Eigen::Matrix<double, 4, 1>
    // control_core::BoxQpOsqp<20> qp(mpc.H(), 10.0);
    control_core::BoxQpOsqp<20> qp(mpc.H(), 10.0);
    // q = F x0    (Eigen::Matrix<double, 20, 1>)
    Eigen::Matrix<double, 20, 1> q = mpc.F()*x0;
    // ASSERT_TRUE(qp.solve(q));
    ASSERT_TRUE(qp.solve(q));
    // differenza massima tra qp.solution() e mpc.unconstrained(x0) < 1e-6   (.cwiseAbs().maxCoeff())
    EXPECT_LT((qp.solution() - mpc.unconstrained(x0)).cwiseAbs().maxCoeff(), 1e-6);
}

TEST(BoxQpOsqp, TightBoundSaturates)
{
    Eigen::Matrix<double, 4, 4> Ad;
    Eigen::Matrix<double, 4, 1> Bd;
    Eigen::Matrix<double, 4, 4> Q;
    Eigen::Matrix<double, 1, 1> R;
    setupCartPole(Ad, Bd, Q, R);

    Eigen::Matrix<double, 4, 4> P;
    Eigen::Matrix<double, 1, 4> K;

    bool ok = control_core::dlqr<4, 1>(Ad, Bd, Q, R, 100000, 1e-12, P, K);
    ASSERT_TRUE(ok);
    control_core::CondensedMpc<4, 1, 20> mpc(Ad, Bd, Q, R, P);
    Eigen::Matrix<double, 4, 1> x0 = Eigen::Matrix<double, 1, 4>::Zero();
    x0 << 0.0, 0.0, 0.1, 0.0;
    control_core::BoxQpOsqp<20> qp(mpc.H(), 2.0);
    // q = F x0    (Eigen::Matrix<double, 20, 1>)
    Eigen::Matrix<double, 20, 1> q = mpc.F()*x0;
    // ASSERT_TRUE(qp.solve(q));
    ASSERT_TRUE(qp.solve(q));
    // solution()(0) = 2            tolleranza 1e-6
    // solution()(8) = 1.68797697   tolleranza 1e-6
    // solution().cwiseAbs().maxCoeff() <= 2.0 + 1e-6
    EXPECT_NEAR(qp.solution()(0), 2, 1e-6);
    EXPECT_NEAR(qp.solution()(8), 1.68797697, 1e-6);
    EXPECT_LT(qp.solution().cwiseAbs().maxCoeff(), 2.0 + 1e-6);
}

TEST(BoxQpOsqp, ClosedLoopBox)
{
    // setup identico a TightBoundSaturates (u_max = 2.0), stesso x0 = (0, 0, 0.1, 0)
    Eigen::Matrix<double, 4, 4> Ad;
    Eigen::Matrix<double, 4, 1> Bd;
    Eigen::Matrix<double, 4, 4> Q;
    Eigen::Matrix<double, 1, 1> R;
    setupCartPole(Ad, Bd, Q, R);

    Eigen::Matrix<double, 4, 4> P;
    Eigen::Matrix<double, 1, 4> K;

    bool ok = control_core::dlqr<4, 1>(Ad, Bd, Q, R, 100000, 1e-12, P, K);
    ASSERT_TRUE(ok);
    control_core::CondensedMpc<4, 1, 20> mpc(Ad, Bd, Q, R, P);
    Eigen::Matrix<double, 4, 1> x0 = Eigen::Matrix<double, 1, 4>::Zero();
    x0 << 0.0, 0.0, 0.1, 0.0;
    control_core::BoxQpOsqp<20> qp(mpc.H(), 2.0);
    Eigen::Matrix<double, 4, 1> x = x0;

    Eigen::Matrix<double, 20, 1> q = Eigen::Matrix<double, 20, 1>::Zero();
    int n_sat{0};
    double u_first{0.0};
    // PRIMA del ciclo:
    //   x  = x0                    (Eigen::Matrix<double, 4, 1>)
    //   q                          (Eigen::Matrix<double, 20, 1>)
    //   int n_sat{0};   double u_first{0.0};

    // ciclo k = 0 … 249:
    //   q = F x
    //   ASSERT_TRUE(qp.solve(q));
    //   u = solution()(0)          ← si applica SOLO il primo ingresso
    //   se k == 0 → u_first = u
    //   EXPECT_LE(|u|, 2.0 + 1e-6)          (std::abs)
    //   se |u| > 2.0 - 1e-6 → ++n_sat
    //   x = Ad x + Bd u            ← Bd è 4×1, u è uno scalare

    for(int k{0}; k<250; ++k)
    {
        q = mpc.F()*x;
        ASSERT_TRUE(qp.solve(q));
        double u{ qp.solution()(0) };
        if(k == 0)
            u_first = u;
        EXPECT_LE(std::abs(u), 2.0 + 1e-6);
        if(std::abs(u) > 2.0 - 1e-6)
            ++n_sat;
        x = Ad*x + Bd*u;
    }
    // DOPO il ciclo:
    //   u_first = 2                tolleranza 1e-6
    EXPECT_NEAR(u_first, 2, 1e-6);
    //   n_sat = 8                  (EXPECT_EQ)
    EXPECT_EQ(n_sat, 8);
    //   x.norm() = 7.490646654e-3  tolleranza 1e-6
    EXPECT_NEAR(x.norm(), 7.490646654e-3, 1e-6);
}
