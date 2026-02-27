#pragma once
#include <algorithm>
#include <initializer_list>
#include <memory>
#include<iostream>
#include <cmath>
#include <numeric>
namespace Main {
    class My_Complex {
        private :
            double real;
            double imag;
        public :
            My_Complex(double re, double im):real(re),imag(im)
            { }
            My_Complex():real(0),imag(0)
            { }

            friend std::ostream& operator << (std::ostream& os, const My_Complex& src)
            {
                char plus;
                if (src.imag>0)
                    plus = '+';
                else
                    plus = '-';
                return os <<src.real<<" "<<plus<<" i"<<std::abs(src.imag);
            };
            double operator * (const My_Complex&) const;
            My_Complex operator + (const My_Complex&) const;
            My_Complex& operator += (const My_Complex&);
            My_Complex& operator = (const My_Complex&);

            double getReal() const {return real;};
            double getImage() const{return imag;};
            void setReal(double re){real=re;};
            void setImage(double im){imag=im;};

            bool isAdjacent(const My_Complex&) const;
            double abs() const;
    };

    template <class T>
    class My_Array {
    private :
        std::unique_ptr<T[]>arr;
        size_t len;
    public :
        My_Array<T>():arr(nullptr),len(0)
        { }
        My_Array<T>(std::initializer_list<T>);
        My_Array<T>(const My_Array&);
        ~My_Array<T>() = default;

        friend std::ostream& operator <<(std::ostream& os, const My_Array& src)
        {
            src.print();
            return os << std::endl;
        };
        My_Array& operator + (const My_Array&) const;
        My_Array& operator = (const My_Array&);
        My_Array& operator += (const My_Array&);
        T& operator[] (size_t pos) const{return arr.get()[pos];}

        size_t getLen() const {return len;}
        void print() const;
        T summ () const;
        My_Complex maxabs() const;
        bool func () const;
    };
    #include "classes/iml.tpp"
}


