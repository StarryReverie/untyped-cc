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

int main() {
    int count = 0;
    int i = 2;
    while (i < 200) {
        if (is_prime(i)) {
            println_int(i);
            count = count + 1;
        }
        i = i + 1;
    }
    println_int(count);
    return 0;
}
