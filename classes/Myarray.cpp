#include "../Array_Complex_Header.h"
#include <algorithm>
#include <cmath>
#include <numeric>

void Main::My_Array::print() {
    if (len == 0)
        throw std::runtime_error("cant find print cz array is empty");
    std::for_each(arr.get(), arr.get()+len, [](My_Complex el) {
        std::cout << el << std::endl;
    });
}

Main::My_Complex Main::My_Array::summ () const {
    if (len == 0)
        throw std::runtime_error("cant find summ cz array is empty");
    My_Complex start{0,0};
    return std::accumulate(arr.get(), arr.get()+len, start);
}

Main::My_Complex Main::My_Array::maxabs() const {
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

bool Main::My_Array::func () const {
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

Main::My_Array::My_Array(std::initializer_list<My_Complex> src) {
    len =src.size();
    My_Complex* array = new My_Complex[len];
    arr.reset(array);
    std::copy(src.begin(), src.end(), arr.get());
}

Main::My_Array::My_Array(const My_Array& src) {
    len =src.len;
    My_Complex* array = new My_Complex[len];
    arr.reset(array);
    std::copy(src.arr.get(), src.arr.get()+len, arr.get());
}
