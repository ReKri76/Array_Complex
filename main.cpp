#include "Array_Complex_Header.h"
int main() {
    try {
        Main::My_Array data{
                    {1,2},{3,4},{1,-2}, {-4,4}
        };
//-----------------------------------------------
        std::cout<<"OVERLOAD: "<<std::endl;
        std::cout<<data<<std::endl;
        Main::My_Complex com1;
        Main::My_Complex com2;
        com1=Main::My_Complex{1,2};
        com2=Main::My_Complex{2,1};
        std::cout<<com1+com2<<std::endl;
        std::cout<<"OVERLOAD"<<std::endl;
//-----------------------------------------------
        data.print();
        Main::My_Complex tmp = data.summ();
        std::cout<<"summ: " <<tmp.getReal()<<" + i"<<tmp.getImage()<< std::endl;
        tmp=data.maxabs();
        std::cout<<"value with max abs: "<<tmp.getReal()<<" + i"<<tmp.getImage()<<std::endl;
        std::cout<<data.func()<<std::endl;
    }
    catch (std::runtime_error& e) {
        std::cout<<"runtime_error: "<<e.what()<<std::endl;
    }
    catch (std::bad_alloc& e) {
        std::cout<<"bad_alloc: "<< e.what()<<std::endl;
    }
    catch (...) {
        std::cout<<"unknown error"<<std::endl;
    }

}