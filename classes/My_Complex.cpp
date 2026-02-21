
#include <cmath>

#include "../Array_Complex_Header.h"

double Main::My_Complex::getReal() {
    return real;
}

double Main::My_Complex::getImage() {
    return image;
}

void Main::My_Complex::setReal(double real) {
    this->real = real;
}

void Main::My_Complex::setImage(double image) {
    this->image = image;
}
double Main::My_Complex::abs() {
    return std::sqrt(image*image+real*real);
}

double Main::My_Complex::operator * (const My_Complex& src) {
    double result=image*src.image+real*src.real;
    return result;
}

bool Main::My_Complex::isAdjacent(const My_Complex & src) {
    return (real==src.real && image==-src.image);
}

Main::My_Complex Main::My_Complex::operator + (const My_Complex& src) const {
    My_Complex res = My_Complex{real + src.real, image + src.image};
    return res;
}

Main::My_Complex& Main::My_Complex::operator+=(const My_Complex& src) {
    *this=*this+src;
    return *this;
}

Main::My_Complex& Main::My_Complex::operator=(const My_Complex*  src) {
    real=src->real;
    image=src->image;
    return *this;
}
