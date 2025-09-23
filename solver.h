#ifndef SOLVER_H
#define SOLVER_H

#include <fstream>
#include "lexer.h"
#include <string>


class Solver
{
private:
    double x_b, x_e, y_b, y_e, hx, hy, t_e, coef_t, tau;
public:
    std::function<double (double, double, double)> gran_fun, begin_fun ;
    double** u;
    int nx, ny, nt, index_gran;;
    void set_net(double x1, double x2,double hx,double y1,double y2,double hy, double t);
    void set_coef(double);
    void set_gran_yslov(std::string );
    void set_number_yslov(int);
    void set_begin_yslov (std::string );
    Solver();



    void solve_teplo();
};

#endif // SOLVER_H
