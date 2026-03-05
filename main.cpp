//Чамкин Атон; 25вп3; вариант - 8;
#include "Array_Complex_Header.h"
int main()
{
    try
    {

        const Main::My_Array<Main::My_Complex<int>& data1
        {
            {1, 2}, {3, 4},
        };
        const Main::My_Array<Main::My_Complex<int>& data2
        {
                {1, -2}, {-4, 4}
        };
        const Main::My_Array<Main::My_Complex>& data=data1+data2;
        std::cout<<data<<std::endl;
        Main::My_Complex tmp = data.summ();
        std::cout<<"summ: " <<tmp<< std::endl;
        tmp=data.maxabs();
        std::cout<<"value with max abs: "<<tmp<<std::endl;
        std::cout<<data.func()<<std::endl;
    }
    catch (std::runtime_error& e)
    {
        std::cout<<"runtime_error: "<<e.what()<<std::endl;
    }
    catch (std::bad_alloc& e)
    {
        std::cout<<"bad_alloc: "<< e.what()<<std::endl;
    }
    catch (...)
    {
        std::cout<<"unknown error"<<std::endl;
    }
}