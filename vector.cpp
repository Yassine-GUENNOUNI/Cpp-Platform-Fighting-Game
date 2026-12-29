#include "vector.h"
#include <cmath>
using namespace std;

// Class

double Vector::get_x() {
    return coord[0];
}

double Vector::get_y() {
    return coord[1];
}

void Vector::set_x(double a) {
    coord[0]=a;
}

void Vector::set_y(double a) {
    coord[1]=a;
}

Vector Vector::operator+(Vector b) {
    Vector c;
    c.set_x(get_x()+b.get_x());
    c.set_y(get_y()+b.get_y());
    return c;
}

Vector Vector::operator-(Vector b) {
    Vector c;
    c.set_x(get_x()-b.get_x());
    c.set_y(get_y()-b.get_y());
    return c;
}

Vector Vector::operator*( double lambda) {
    Vector c;
    c.set_x(get_x() * lambda);
    c.set_y(get_y() * lambda);
    return c;
}

Vector Vector::operator/(double lambda) {
    Vector c;
    c.set_x(get_x() / lambda);
    c.set_y(get_y() / lambda);
    return c;
}

double Vector::operator*(Vector b) {
    return get_x() * b.get_x() + get_y() * b.get_y();
}

double Vector::norm() {
    return sqrt( get_x() * get_x() + get_y() * get_y() );
}

Vector Vector::rotate( double angle) {
    assert (DIM==2);
    angle *= M_PI / 180;
    Vector c;
    double co = cos(angle);
    double si = sin(angle);
    c.set_x(co * get_x() + si * get_y());
    c.set_y( - si * get_x() + co * get_y());
    return c;
}
