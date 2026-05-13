int main() {
    int i = 0;
    while (i < 3) {
        int j = 0;
        while (j < 3) {
            int k = 0;
            while (k < 3) {
                if (i == 1 && j == 1) {
                    break;
                }
                if (k == 2) {
                    k = k + 1;
                    continue;
                }
                println_int(i * 100 + j * 10 + k);
                k = k + 1;
            }
            j = j + 1;
        }
        i = i + 1;
    }
    return 0;
}
