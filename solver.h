#ifndef SOLVER_H
#define SOLVER_H

#include <fstream>


class Solver
{
private:
    double x_b, x_e, y_b, y_e, hx, hy, t_e, coef_t, tau;
public:
    double** u;
    int nx, ny, nt;
    void set_net(double x1, double x2,double hx,double y1,double y2,double hy, double t);
    void set_coef(double);
    Solver();



    void solve_teplo();
};

#endif // SOLVER_H
