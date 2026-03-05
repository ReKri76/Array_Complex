#pragma once
#include <algorithm>
#include <initializer_list>
#include <memory>
#include <iostream>
#include <cmath>
#include <complex>
#include <numeric>

namespace Main
{
    template <class T>
    class My_Complex
    {
    protected:
        T real;
        T imag;
    public:
        My_Complex(T re, T im) : real(re), imag(im)
        { }
        My_Complex() : real(0), imag(0)
        { }
        ~My_Complex() = default;

        friend std::ostream& operator<<(std::ostream& os, const My_Complex& src)
        {
            char plus;
            if (src.imag > 0)
                plus = '+';
            else
                plus = '-';
            return os << src.real << " " << plus << " i" << std::abs(src.imag);
        };
        double operator*(const My_Complex&) const;
        My_Complex operator+(const My_Complex&) const;
        My_Complex& operator+=(const My_Complex&);
        My_Complex& operator=(const My_Complex&);

        double getReal() const { return real; };
        double getImage() const { return imag; };
        void setReal(double re) { real = re; };
        void setImage(double im) { imag = im; };

        bool isAdjacent(const My_Complex&) const;
        double abs() const;
    };

    template <class T>
    class My_Array
    {
    protected:
        std::unique_ptr<My_Complex<T>[]> arr;
        size_t len{};
    public:
        My_Array() : arr(nullptr), len(0)
        { }
        My_Array(std::initializer_list<T>);
        My_Array(const My_Array&);
        ~My_Array() = default;

        friend std::ostream& operator<<(std::ostream& os, const My_Array& src)
        {
            src.print();
            return os;
        };
        My_Array operator+(const My_Array&) const;
        My_Array& operator=(const My_Array&);
        My_Complex<T>& operator[](size_t pos) { return arr.get()[pos]; }
        const My_Complex<T>& operator[](size_t pos) const { return arr.get()[pos]; }

        size_t getLen() const { return len; }
        void print() const;
        My_Complex<T> summ() const;
        My_Complex<T> maxabs() const;
        bool func() const;
    };

    // =========================================================================
    // My_Complex
    // =========================================================================
    template <class T>
    double My_Complex<T>::operator*(const My_Complex& src) const
    {
        double result = imag * src.imag + real * src.real;
        return result;
    }

    template <class T>
    My_Complex<T> My_Complex<T>::operator+(const My_Complex& src) const
    {
        return My_Complex{ real + src.real, imag + src.imag };
    }

    template <class T>
    My_Complex<T>& My_Complex<T>::operator=(const My_Complex& src)
    {
        real = src.real;
        imag = src.imag;
        return *this;
    }

    template <class T>
    My_Complex<T>& My_Complex<T>::operator+=(const My_Complex& src)
    {
        *this = *this + src;
        return *this;
    }

    template <class T>
    double My_Complex<T>::abs() const
    {
        return std::sqrt(imag * imag + real * real);
    }

    template <class T>
    bool My_Complex<T>::isAdjacent(const My_Complex& src) const
    {
        return (real == src.real && imag == -src.imag);
    }

    // =========================================================================
    // My_Array
    // =========================================================================

    template <class T>
    My_Array<T>::My_Array(std::initializer_list<T> src)
    {
        len = src.size();
        arr = std::make_unique<T[]>(len);
        std::copy(src.begin(), src.end(), arr.get());
    }

    template <class T>
    My_Array<T>::My_Array(const My_Array& src)
    {
        len = src.len;
        arr = std::make_unique<T[]>(len);
        std::copy(src.arr.get(), src.arr.get() + len, arr.get());
    }

    template <class T>
    My_Array<T>& My_Array<T>::operator=(const My_Array& src)
    {
        if (this == &src)
            return *this;
        len = src.len;
        arr = std::make_unique<T[]>(len);
        std::copy(src.arr.get(), src.arr.get() + len, arr.get());
        return *this;
    }

    template <class T>
    My_Array<T> My_Array<T>::operator+(const My_Array<T>& src) const
    {
        My_Array<T> result;
        result.len = len + src.len;
        result.arr = std::make_unique<T[]>(result.len);
        std::copy(arr.get(), arr.get() + len, result.arr.get());
        std::copy(src.arr.get(), src.arr.get() + src.len, result.arr.get() + len);
        return result;
    }

    template <class T>
    void My_Array<T>::print() const
    {
        if (len == 0)
            throw std::runtime_error("cant printing cz array is empty");

        std::for_each(arr.get(), arr.get() + len, [](const T& el)
            {
                std::cout << el << std::endl;
            });
    }

    template <>
    My_Complex<T> My_Array<T>::summ() const
    {
        if (len == 0)
            throw std::runtime_error("cant find summ cz array is empty");

        T start{};
        return std::accumulate(arr.get(), arr.get() + len, start);
    }

    template <class T>
    My_Complex<T> My_Array::maxabs() const
    {
        if (len == 0)
            throw std::runtime_error("cant find maxabs cz array is empty");

        My_Complex<T1> res{0, 0};
        double max = 0;
        std::for_each(arr.get(), arr.get() + len, [&res, &max](const My_Complex<T1>& el)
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

    template <>
    bool My_Array<My_Complex>::func() const
    {
        if (len == 0)
            throw std::runtime_error("cant find logical func cz array is empty");

        auto res = std::make_unique<double[]>(len);
        int index = 0;
        for (size_t i = 0; i < len; i++)
        {
            for (size_t j = i; j < len; j++)
            {
                if (arr.get()[i].isAdjacent(arr.get()[j]))
                {
                    auto temp = arr.get()[i] * arr.get()[j];
                    if (std::find(res.get(), res.get() + index, temp) != res.get() + index)
                        return true;

                    res.get()[index++] = temp;
                }
            }
        }
        return false;
    }
}