#pragma once
#include <algorithm>
#include <initializer_list>
#include <memory>
#include<iostream>
#include <cmath>
#include <numeric>
namespace Main {
    class My_Complex {
        protected:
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
    protected:
        std::unique_ptr<T[]>arr;
        size_t len{};
    public :
        My_Array():arr(nullptr),len(0)
        { }
        My_Array(std::initializer_list<T>);
        My_Array(const My_Array&);
        My_Array(std::unique_ptr<T>);
        ~My_Array() = default;

        friend std::ostream& operator <<(std::ostream& os, const My_Array& src)
        {
            src.print();
            return os;
        };
        My_Array operator + (const My_Array&) const;
        My_Array& operator = (const My_Array&);
        T& operator[] (size_t pos) const{return arr.get()[pos];}

        size_t getLen() const {return len;}
        void print() const;
        T summ () const;
        My_Complex maxabs() const;
        bool func () const;
    };

//===== ====================================================================
//My_Complex
//=========================================================================

double My_Complex::operator * (const My_Complex& src) const
{
    double result=imag*src.imag+real*src.real;
    return result;
}

My_Complex My_Complex::operator + (const My_Complex& src) const
{
    return My_Complex{real + src.real, imag + src.imag};
}

My_Complex& My_Complex::operator=(const My_Complex&  src)
{
    real=src.real;
    imag=src.imag;
    return *this;
}

My_Complex& My_Complex::operator+=(const My_Complex& src)
{
    *this=*this+src;
    return *this;
}

double My_Complex::abs() const
{
    return std::sqrt(imag*imag + real*real);
}



bool My_Complex::isAdjacent(const My_Complex & src) const
{
    return (real==src.real && imag==-src.imag);
}

//=========================================================================
//My_array
//=========================================================================

template <class T>
My_Array<T>::My_Array(std::initializer_list<T> src)
{
    len =src.size();
    T* array = new T[len];
    arr.reset(array);
    std::copy(src.begin(), src.end(), arr.get());
}

template <class T>
My_Array<T>::My_Array(const My_Array& src)
{
    len =src.len;
    T* array = new T[len];
    arr.reset(array);
    std::copy(src.arr.get(), src.arr.get()+len, arr.get());
}

template <class T>
My_Array<T>::My_Array(const std::unique_ptr<T> src)
{
    size_t lent = len+sizeof(src.arr.get())/sizeof(T);
    T* array = new T[lent];
    arr.reset(array);
    std::copy(src.arr.get(), src.arr.get()+len, arr.get());
}

template<class T>
My_Array<T> &My_Array<T>::operator=(const My_Array & src)
{
    len =src.len;
    T* array = new T[len];
    arr.reset(array);
    std::copy(src.arr.get(), src.arr.get()+len, arr.get());
    return *this;
}

template<class T>
My_Array<T> My_Array<T>::operator+(const My_Array& src) const
{
    size_t lent=src.len+len;
    T* array = new T[lent];
    for (int i = 0; i < len; i++)
        array[i]=arr.get()[i];

    for (int i = len; i < lent; i++)
        array[i]=arr.get()[i];

    std::unique_ptr<T> tmp;
    tmp.reset(array);
    return My_Array<T>(tmp) ;
}

template <class T>
void My_Array<T>::print() const
{
    if (len == 0)
        throw std::runtime_error("cant printing cz array is empty");

    std::for_each(arr.get(), arr.get()+len, [](My_Complex el)
        {
        std::cout << el << std::endl;
        });
}

template <class T>
T My_Array<T>::summ() const
{
    if (len == 0)
        throw std::runtime_error("cant find summ cz array is empty");

    T start;
    return std::accumulate(arr.get(), arr.get()+len, start);
}

template <class T>
My_Complex My_Array<T>::maxabs() const
{
    if (len == 0)
        throw std::runtime_error("cant find maxabs cz array is empty");

    My_Complex res{0,0};
    double max=0;
    std::for_each(arr.get(), arr.get()+len, [&res, &max](My_Complex el)
        {
        double absolute = el.abs();
        if (absolute > max)
            {
            res = el;
            max = absolute;
            }
        });
    return res;
}

template <class T>
bool My_Array<T>::func() const
{
    if (len == 0)
        throw std::runtime_error("cant find logical func cz array is empty");

    double res[len];
    int index = 0;
    for (size_t i = 0; i < len; i++)
        {
        for (size_t j = i; j < len; j++)
            {
            if (arr.get()[i].isAdjacent(arr.get()[j]))
                {
                auto temp = arr.get()[i]*arr.get()[j];
                if (std::find(res,res+index,temp)!=res+index)
                    return true;

                res[index++] = temp;
                }
            }
        }
    return false;
}

}


