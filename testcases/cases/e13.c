int ackermann(int m, int n) {
    if (m == 0) {
        return n + 1;
    } else {
        if (n == 0) {
            return ackermann(m - 1, 1);
        } else {
            return ackermann(m - 1, ackermann(m, n - 1));
        }
    }
}

int collatz_len(int n) {
    int steps = 0;
    while (n != 1) {
        if (n % 2 == 0) {
            n = n / 2;
        } else {
            n = 3 * n + 1;
        }
        steps = steps + 1;
    }
    return steps;
}

int is_prime(int n) {
    if (n < 2) {
        return 0;
    }
    if (n == 2) {
        return 1;
    }
    if (n % 2 == 0) {
        return 0;
    }
    int i = 3;
    while (i * i <= n) {
        if (n % i == 0) {
            return 0;
        }
        i = i + 2;
    }
    return 1;
}

int fib(int n) {
    if (n <= 1) {
        return n;
    }
    int a = 0;
    int b = 1;
    int i = 2;
    while (i <= n) {
        int tmp = a + b;
        a = b;
        b = tmp;
        i = i + 1;
    }
    return b;
}

int main() {
    println_int(ackermann(3, 3));
    println_int(collatz_len(27));
    println_int(is_prime(997));
    println_int(fib(30));
    println_int(997 & 255 | 16 ^ 3);
    println_int((1 && 0) || (1 && 1));
    println_int(!0 + !1 * 42);
    println_int(-(-(-(-5))));
    return 0;
}
