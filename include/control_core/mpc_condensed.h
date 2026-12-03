#ifndef CONTROL_CORE_MPC_CONDENSED_H
#define CONTROL_CORE_MPC_CONDENSED_H

#include <Eigen/Dense>

namespace control_core
{
template <int Nx, int Nu, int N>
class CondensedMpc
{
public:
    CondensedMpc(const Eigen::Matrix<double, Nx, Nx>& Ad, const Eigen::Matrix<double, Nx, Nu>& Bd,
                 const Eigen::Matrix<double, Nx, Nx>& Q, const Eigen::Matrix<double, Nu, Nu>& R,
                 const Eigen::Matrix<double, Nx, Nx>& P)
    {
        // blocco riga r (0…N−1) ↔ x(r+1);  blocco colonna j ↔ u(j)
        Eigen::Matrix<double, N * Nx, Nx> Sx = Eigen::Matrix<double, N * Nx, Nx>::Zero();
        Eigen::Matrix<double, N * Nx, N * Nu> Su = Eigen::Matrix<double, N * Nx, N * Nu>::Zero();
        Eigen::Matrix<double, N * Nx, N * Nx> Qm = Eigen::Matrix<double, N * Nx, N * Nx>::Zero();
        Eigen::Matrix<double, N * Nu, N * Nu> Rm = Eigen::Matrix<double, N * Nu, N * Nu>::Zero();
        // Sx (N·Nx × Nx), Su (N·Nx × N·Nu), Qbar (N·Nx × N·Nx), Rbar (N·Nu × N·Nu):
        //   locali nel costruttore, partono da Zero()
        // blocchi con .block(riga0, col0, righe, colonne)   (4 argomenti)
        for (int r{ 0 }; r < N; ++r)
        {
            if (r == 0)
            {
                Sx.block(0, 0, Nx, Nx) = Ad;
            }
            else
            {
                Sx.block(r * Nx, 0, Nx, Nx) = Ad * Sx.block((r - 1) * Nx, 0, Nx, Nx);
            }
            Su.block(r * Nx, r * Nu, Nx, Nu) = Bd;
            for (int j{ 0 }; j < r; ++j)
            {
                Su.block(r * Nx, j * Nu, Nx, Nu) = Ad * Su.block((r - 1) * Nx, j * Nu, Nx, Nu);
            }
        }

        for (int r{ 0 }; r < N; ++r)
        {
            Qm.block(r * Nx, r * Nx, Nx, Nx) = Q;
            Rm.block(r * Nu, r * Nu, Nu, Nu) = R;
        }
        Qm.block((N - 1) * Nx, (N - 1) * Nx, Nx, Nx) = P;

        m_H = 2 * (Su.transpose() * Qm * Su + Rm);
        m_F = 2 * Su.transpose() * Qm * Sx;
    }

    const Eigen::Matrix<double, N * Nu, N * Nu>& H() const { return m_H; }
    const Eigen::Matrix<double, N * Nu, Nx>& F() const { return m_F; }

    // U* = −H⁻¹ F x0  con ldlt()
    Eigen::Matrix<double, N * Nu, 1> unconstrained(const Eigen::Matrix<double, Nx, 1>& x0) const
    {
        Eigen::Matrix<double, N * Nu, 1> Ust = -m_H.ldlt().solve(m_F * x0);
        return Ust;
    }

private:
    // m_H, m_F
    Eigen::Matrix<double, N * Nu, N * Nu> m_H;
    Eigen::Matrix<double, N * Nu, Nx> m_F;
};
} // namespace control_core

#endif
