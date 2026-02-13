#pragma once
#include <initializer_list>
#include <memory>
#include<iostream>
namespace Main {
    class My_Complex {
        private :
            double real;
            double image;
        public :
            double getReal();
            double getImage();
            void setReal(double real);
            void setImage(double image);
            My_Complex(double re, double im):real(re),image(im){};
            My_Complex():real(0),image(0){};
            void operator << (const My_Complex&);
            double abs();
            double operator * (const My_Complex&);
            bool isAdjacent(const My_Complex&);
            My_Complex& operator + (const My_Complex&);
            My_Complex& operator += (const My_Complex&);
            void operator = (const My_Complex&);
    };
    class Array {
    private :
        std::unique_ptr<My_Complex>arr;
        size_t len;
    public :
        Array():arr(nullptr),len(0){};
        Array(std::initializer_list<My_Complex[]>);
        Array(const Array&);
        void print();
        My_Complex summ ();
        My_Complex maxabs();
        bool func ();
    };
}
