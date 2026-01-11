#include "../exercise.h"
#include <algorithm> 
// READ: 析构函数 <https://zh.cppreference.com/w/cpp/language/destructor>
// READ: RAII <https://learn.microsoft.com/zh-cn/cpp/cpp/object-lifetime-and-resource-management-modern-cpp?view=msvc-170>

/// @brief 任意缓存容量的斐波那契类型。
/// @details 可以在构造时传入缓存容量，因此需要动态分配缓存空间。
class DynFibonacci {
    size_t *cache;
    int cached;
    int capacity;

public:
    // TODO: 实现动态设置容量的构造器
     DynFibonacci(int capacity): capacity(capacity), cached(0){
        cache = new size_t[capacity];
        if (capacity > 0) {
            cache[0] = 0;  
            cached = 1;
     }
     if (capacity > 1) {
            cache[1] = 1;  
            cached = 2;
        }
    }

    // TODO: 实现析构器，释放缓存空间
 ~DynFibonacci() {
        delete[] cache;
    }

    // TODO: 实现正确的缓存优化斐波那契计算
    size_t get(int i) {
        if (i < 0 || i >= capacity) {
            return 0;  
        }
        
        if (i >= cached) {
            if (cached == 0 && capacity > 0) {
                cache[0] = 0;
                cached = 1;
            }
            if (cached == 1 && capacity > 1) {
                cache[1] = 1;
                cached = 2;
            }

            for (; cached <= i; ++cached) {
                cache[cached] = cache[cached - 1] + cache[cached - 2];
            }
        }
        
        return cache[i];
    }
};

int main(int argc, char **argv) {
    DynFibonacci fib(12);
    ASSERT(fib.get(10) == 55, "fibonacci(10) should be 55");
    std::cout << "fibonacci(10) = " << fib.get(10) << std::endl;
    return 0;
}
