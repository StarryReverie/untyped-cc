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

int main() {
    println_int(ackermann(0, 0));
    println_int(ackermann(1, 1));
    println_int(ackermann(2, 2));
    println_int(ackermann(3, 3));
    return 0;
}
