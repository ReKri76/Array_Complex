#pragma once
#include <algorithm>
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
            friend std::ostream& operator << (std::ostream& os, const My_Complex& src){
                char plus;
                if (src.image>0)
                    plus = '+';
                else
                    plus = '-';
                return os <<src.real<<" "<<plus<<" i"<<std::abs(src.image);
            };
            double abs();
            double operator * (const My_Complex&);
            bool isAdjacent(const My_Complex&);
            My_Complex operator + (const My_Complex&) const;
            My_Complex& operator += (const My_Complex&);
            My_Complex& operator = (const My_Complex*);
    };

    class My_Array {
    private :
        std::unique_ptr<My_Complex>arr;
        size_t len;
    public :
        My_Array():arr(nullptr),len(0){};
        My_Array(std::initializer_list<My_Complex>);
        My_Array(const My_Array&);
        friend std::ostream& operator <<(std::ostream& os, const My_Array& src)
        {
            return os << src.arr.get() << std::endl;
        };
        void print();
        My_Complex summ () const;
        My_Complex maxabs() const;
        bool func () const;
    };
}
