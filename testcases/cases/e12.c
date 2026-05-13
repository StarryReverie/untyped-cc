int hanoi_moves(int n) {
    if (n == 1) {
        return 1;
    } else {
        return 2 * hanoi_moves(n - 1) + 1;
    }
}

int main() {
    int i = 1;
    while (i <= 10) {
        println_int(hanoi_moves(i));
        i = i + 1;
    }
    return 0;
}
