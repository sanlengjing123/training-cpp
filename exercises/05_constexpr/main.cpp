#include "../exercise.h"

constexpr unsigned long long fibonacci(int i) {
    switch (i) {
        case 0:
            return 0;
        case 1:
            return 1;
        default:
            unsigned long long a = 0, b = 1;
            for (int j = 2; j <= i; ++j) {
                unsigned long long next = a + b;
                a = b;
                b = next;
            }

            return b;
    }
}

int main(int argc, char **argv) {
    constexpr auto FIB20 = fibonacci(20);
    ASSERT(FIB20 == 6765, "fibonacci(20) should be 6765");
    std::cout << "fibonacci(20) = " << FIB20 << std::endl;

    // TODO: 观察错误信息，修改一处，使代码编译运行
    // PS: 编译运行，但是不一定能算出结果……

    //by dzy:问题不在 constexpr 步骤限制本身，而在于 fibonacci(90) 用朴素递归时，即使调高步骤上限，编译期计算量也大到不现实；而运行时算也会因为指数级递归慢到几乎出不来结果。

    //所以“修改一处”的正确方向是：把递归改成迭代，让 fibonacci 的计算量从指数级降到线性级，这样编译期 constexpr 求值就能在默认步骤限制内完成，运行也能立刻出结果
    constexpr auto ANS_N = 90;
    constexpr auto ANS = fibonacci(ANS_N);
    std::cout << "fibonacci(" << ANS_N << ") = " << ANS << std::endl;

    return 0;
}
