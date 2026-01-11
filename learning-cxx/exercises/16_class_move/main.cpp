#include "../exercise.h"
#include <utility> 
// READ: 左值右值（概念）<https://learn.microsoft.com/zh-cn/cpp/c-language/l-value-and-r-value-expressions?view=msvc-170>
// READ: 左值右值（细节）<https://zh.cppreference.com/w/cpp/language/value_category>
// READ: 关于移动语义 <https://learn.microsoft.com/zh-cn/cpp/cpp/rvalue-reference-declarator-amp-amp?view=msvc-170#move-semantics>
// READ: 如果实现移动构造 <https://learn.microsoft.com/zh-cn/cpp/cpp/move-constructors-and-move-assignment-operators-cpp?view=msvc-170>

// READ: 移动构造函数 <https://zh.cppreference.com/w/cpp/language/move_constructor>
// READ: 移动赋值 <https://zh.cppreference.com/w/cpp/language/move_assignment>
// READ: 运算符重载 <https://zh.cppreference.com/w/cpp/language/operators>

class DynFibonacci {
    size_t *cache;
    int cached;
int capacity; 
public:
    // TODO: 实现动态设置容量的构造器
     DynFibonacci(int capacity): capacity(capacity), cached(0) {
        // 动态分配缓存数组
        cache = new size_t[capacity];
        
        if (capacity > 0) {
            cache[0] = 0;  // F(0) = 0
            cached = 1;
        }
        if (capacity > 1) {
            cache[1] = 1;  // F(1) = 1
            cached = 2;
        }
    }
    // TODO: 实现移动构造器
    DynFibonacci(DynFibonacci &&other) noexcept
        : cache(other.cache), cached(other.cached), capacity(other.capacity) {
        other.cache = nullptr;
        other.cached = 0;
        other.capacity = 0;
    }

    // TODO: 实现移动赋值
    // NOTICE: ⚠ 注意移动到自身问题 ⚠
     DynFibonacci &operator=(DynFibonacci &&other) noexcept {
        if (this != &other) {
            delete[] cache;
            
            cache = other.cache;
            cached = other.cached;
            capacity = other.capacity;
        
            other.cache = nullptr;
            other.cached = 0;
            other.capacity = 0;
        }
        return *this;
    }

    // TODO: 实现析构器，释放缓存空间
    ~DynFibonacci(){
        delete[] cache;
    };

    // TODO: 实现正确的缓存优化斐波那契计算
    size_t operator[](int i) {
        // 检查索引是否在有效范围内
        if (i < 0 || i >= capacity) {
            return 0;  // 索引无效，返回0
        }
        
        // 如果请求的索引还没有被缓存，则计算并缓存
        if (i >= cached) {
            // 确保缓存至少包含前两个值
            if (cached == 0 && capacity > 0) {
                cache[0] = 0;
                cached = 1;
            }
            if (cached == 1 && capacity > 1) {
                cache[1] = 1;
                cached = 2;
            }
            
            // 计算并缓存直到第 i 个斐波那契数
            for (; cached <= i; ++cached) {
                cache[cached] = cache[cached - 1] + cache[cached - 2];
            }
        }
        
        return cache[i];
    }

    // NOTICE: 不要修改这个方法
    size_t operator[](int i) const {
        ASSERT(i <= cached, "i out of range");
        return cache[i];
    }

    // NOTICE: 不要修改这个方法
    bool is_alive() const {
        return cache;
    }
};


int main(int argc, char **argv) {
    DynFibonacci fib(12);
    ASSERT(fib[10] == 55, "fibonacci(10) should be 55");

    DynFibonacci const fib_ = std::move(fib);
    ASSERT(!fib.is_alive(), "Object moved");
    ASSERT(fib_[10] == 55, "fibonacci(10) should be 55");

    DynFibonacci fib0(6);
    DynFibonacci fib1(12);

    fib0 = std::move(fib1);
    fib0 = std::move(fib0);
    ASSERT(fib0[10] == 55, "fibonacci(10) should be 55");

    return 0;
}
