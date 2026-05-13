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

int main() {
    int i = 1;
    int max_len = 0;
    int max_n = 0;
    while (i <= 1000) {
        int len = collatz_len(i);
        if (len > max_len) {
            max_len = len;
            max_n = i;
        }
        i = i + 1;
    }
    println_int(max_n);
    println_int(max_len);
    return 0;
}
