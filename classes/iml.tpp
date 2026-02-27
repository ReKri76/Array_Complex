//===== ====================================================================
//My_Complex
//=========================================================================
double My_Complex::abs() const
{
    return std::sqrt(imag*imag + real*real);
}

double My_Complex::operator * (const My_Complex& src) const
{
    double result=imag*src.imag+real*src.real;
    return result;
}

bool My_Complex::isAdjacent(const My_Complex & src) const
{
    return (real==src.real && imag==-src.imag);
}
My_Complex My_Complex::operator + (const My_Complex& src) const
{
    My_Complex res = My_Complex{real + src.real, imag + src.imag};
    return res;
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

//=========================================================================
//My_array
//=========================================================================

template <class T>
void My_Array<T>::print() const
{
    if (len == 0)
        throw std::runtime_error("cant printing cz array is empty");
    std::for_each(arr.get(), arr.get()+len, [](My_Complex el){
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
    std::for_each(arr.get(), arr.get()+len, [&res, &max](My_Complex el) {
        double absolute = el.abs();
        if (absolute > max) {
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
    for (size_t i = 0; i < len; i++) {
        for (size_t j = i; j < len; j++) {
            if (arr.get()[i].isAdjacent(arr.get()[j])) {
                auto temp = arr.get()[i]*arr.get()[j];
                if (std::find(res,res+index,temp)!=res+index)
                    return true;
                res[index++] = temp;
            }
        }
    }
    return false;
}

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

template<class T>
My_Array<T> &My_Array<T>::operator=(const My_Array & src) {
    {
        len =src.len;
        T* array = new T[len];
        arr.reset(array);
        std::copy(src.arr.get(), src.arr.get()+len, arr.get());
        return *this;
    }
}

template<class T>
My_Array<T> &My_Array<T>::operator+(My_Array& src) const {
    size_t size = len+src.len;
    std::unique_ptr<T> res(new T[size]);
    std::copy(arr.get(), arr.get()+len, res.get());
    std::copy(src.arr.get(), src.arr.get()+src.len, res.get());

    return *this;
}
