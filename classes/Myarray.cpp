#include "../Array_Complex_Header.h"
#include <algorithm>
#include <cmath>

void Main::Array::print() {
    if (len == 0)
        throw std::runtime_error("cant find summ cz array is empty");
    for (size_t i = 0; i < len; i++) {
        std::cout<<arr.get()[i]<<std::endl;
    }
}

Main::My_Complex Main::Array::summ () {
    if (len == 0)
        throw std::runtime_error("cant find summ cz array is empty");
    My_Complex sum{0,0};
    std::for_each(arr.get(), arr.get()+len, [& sum](My_Complex el) {
        sum+=el;
    });
    return sum;
}

Main::My_Complex Main::Array::maxabs() {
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

bool Main::Array::func () {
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

Main::Array::Array(std::initializer_list<My_Complex> src) {
    len =src.size();
    My_Complex* array = new My_Complex[len];
    arr.reset(array);
    std::copy(src.begin(), src.end(), arr.get());
}

Main::Array::Array(const Array& src) {
    len =src.len;
    My_Complex* array = new My_Complex[len];
    arr.reset(array);
    std::copy(src.arr.get(), src.arr.get()+len, arr.get());
}
