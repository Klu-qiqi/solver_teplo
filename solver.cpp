#include "solver.h"


void Solver::set_net(double x1, double x2, double hx_, double y1, double y2, double hy_, double te)
{
    x_b = x1; x_e=x2; hx=hx_;
    y_b = y1; y_e=y2; hy_=hy;
    t_e = te;
    nx = (x_e-x_b)/hx;
    ny = (y_e-y_b)/hy;
}

void Solver::set_coef(double coef)
{
    coef_t =coef;
}

void Solver::set_gran_yslov(std::string a)
{
      MathParser gran_(a);
      gran_fun = gran_.createFunction();
}

void Solver::set_number_yslov(int a)
{
    index_gran =a;
}

void Solver::set_begin_yslov(std::string a)
{
    MathParser gran_(a);
    begin_fun = gran_.createFunction();
}

Solver::Solver()
{
    tau = 1/(2*coef_t*(1/hx/hx + 1/hy/hy))-10e-6;
    nt = t_e/tau;

}

void Solver::solve_teplo()
{


}
