#include <mathutils/mathutils.h>
#include <cmath>

namespace MathUtils {
    int gcd(int a, int b) {
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }

    int lcm(int a, int b) {
        return (a * b) / gcd(a, b);
    }

    long long factorial(int n) {
        if (n <= 1) return 1;
        long long result = 1;
        for (int i = 2; i <= n; ++i) {
            result *= i;
        }
        return result;
    }

    bool isPerfectSquare(int n) {
        int root = static_cast<int>(std::sqrt(n));
        return root * root == n;
    }
}
