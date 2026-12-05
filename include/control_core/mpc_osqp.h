#ifndef CONTROL_CORE_MPC_OSQP_H
#define CONTROL_CORE_MPC_OSQP_H

#include <Eigen/Dense>
#include <osqp.h>
#include <vector>

namespace control_core
{
// min ½ Uᵀ H U + qᵀ U,   −umax ≤ U ≤ umax
template <int Nz>
class BoxQpOsqp
{
public:
    BoxQpOsqp(const Eigen::Matrix<double, Nz, Nz>& H, double umax)
    {
        int nnz = Nz * (Nz + 1) / 2;

        std::vector<OSQPFloat> Px(nnz);
        std::vector<OSQPInt> Pi(nnz);
        std::vector<OSQPInt> Pp(Nz + 1);

        int k{ 0 };
        for (int j{ 0 }; j < Nz; ++j)
        {
            Pp[j] = k;
            for (int i{ 0 }; i <= j; ++i)
            {
                Px[k] = H(i, j);
                Pi[k] = i;
                ++k;
            }
        }
        Pp[Nz] = k;

        std::vector<OSQPFloat> Ax(Nz);
        std::vector<OSQPInt> Ai(Nz);
        std::vector<OSQPInt> Ap(Nz + 1);
        for (int j{ 0 }; j < Nz; ++j)
        {
            Ax[j] = 1.0;
            Ai[j] = j;
            Ap[j] = j;
        }
        Ap[Nz] = Nz;

        Eigen::Matrix<double, Nz, 1> q = Eigen::Matrix<double, Nz, 1>::Zero();
        Eigen::Matrix<double, Nz, 1> l = -umax * Eigen::Matrix<double, Nz, 1>::Ones();
        Eigen::Matrix<double, Nz, 1> u = umax * Eigen::Matrix<double, Nz, 1>::Ones();

        OSQPCscMatrix P;
        OSQPCscMatrix A;
        OSQPCscMatrix_set_data(&P, Nz, Nz, nnz, Px.data(), Pi.data(), Pp.data());
        OSQPCscMatrix_set_data(&A, Nz, Nz, Nz, Ax.data(), Ai.data(), Ap.data());

        OSQPSettings settings;
        osqp_set_default_settings(&settings);
        settings.verbose = 0;
        settings.eps_abs = 1e-9;
        settings.eps_rel = 1e-9;
        settings.polishing = 0;

        m_flag = osqp_setup(&m_solver, &P, q.data(), &A, l.data(), u.data(), Nz, Nz, &settings);
    }

    ~BoxQpOsqp()
    {
        if (m_solver != nullptr)
        {
            osqp_cleanup(m_solver);
        }
    }

    BoxQpOsqp(const BoxQpOsqp&) = delete;
    BoxQpOsqp& operator=(const BoxQpOsqp&) = delete;

    // false se setup fallito o status_val != OSQP_SOLVED; altrimenti copia la soluzione in m_U
    bool solve(const Eigen::Matrix<double, Nz, 1>& q)
    {
        if (m_flag != 0)
        {
            return false;
        }
        osqp_update_data_vec(m_solver, q.data(), OSQP_NULL, OSQP_NULL);
        osqp_solve(m_solver);
        if (m_solver->info->status_val != OSQP_SOLVED)
        {
            return false;
        }
        for (int i{ 0 }; i < Nz; ++i)
        {
            m_U(i) = m_solver->solution->x[i];
        }
        return true;
    }

    const Eigen::Matrix<double, Nz, 1>& solution() const { return m_U; }

private:
    OSQPSolver* m_solver{ nullptr };
    OSQPInt m_flag{ 0 };
    Eigen::Matrix<double, Nz, 1> m_U;
};
} // namespace control_core

#endif
