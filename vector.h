#pragma once

#include <Imagine/Images.h>
using namespace Imagine;
#include <string>
using namespace std ;

const double dt = 1/60.0;
const double gravite = 350;
const double frottement = 2;
const int DIM = 2;
const int height = 1000;
const int width = height*16/9.0;
const double max_spd = 500;


class Vector {
private:
    double coord[DIM];
public:
    double get_x();
    double get_y();
    void set_x(double a);
    void set_y(double a);
    Vector operator+(Vector b);
    Vector operator-(Vector b);
    double operator*(Vector b);
    Vector operator*(double lambda);
    Vector operator/(double lambda);
    double norm();
    Vector rotate(double angle);
};



