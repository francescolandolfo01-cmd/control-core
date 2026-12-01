#include <gtest/gtest.h>
#include <control_core/cart_pole.h>
#include <control_core/state_space.h>
#include <control_core/dlqr.h>
#include <control_core/rk4.h>
#include <control_core/mpc_condensed.h>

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

TEST(CondensedMpc, UnconstrainedFirstInputIsLqr)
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
    Eigen::Matrix<double, 20, 1> U = mpc.unconstrained(x0);
    EXPECT_NEAR(U(0), -(K*x0)(0), 1e-9);
    EXPECT_NEAR(U(0), 4.160979870360416, 1e-9);
}

TEST(CondensedMpc, HIsSymmetric)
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
    EXPECT_LT((mpc.H() - mpc.H().transpose()).cwiseAbs().maxCoeff(), 1e-6);
}
