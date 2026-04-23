#include <bits/stdc++.h>
using namespace std;

mt19937 rng(1337);

void print_bamboo(int N) {
    cout << N << "\n";
    for (int i = 1; i <= N; ++i) {
        int val = (rng() % 10 == 0) ? 0 : (1 << (rng() % 18));
        cout << val << (i == N ? "\n" : " ");
    }
    for (int i = 1; i < N; ++i) {
        cout << i << " " << i + 1 << "\n";
    }
}

void print_star(int N) {
    cout << N << "\n";
    cout << 0 << " ";
    for (int i = 2; i <= N; ++i) {
        cout << (1 << (rng() % 18)) << (i == N ? "\n" : " ");
    }
    for (int i = 2; i <= N; ++i) {
        cout << 1 << " " << i << "\n";
    }
}

void print_dense(int N) {
    cout << N << "\n";
    for (int i = 1; i <= N; ++i) {
        cout << 262143 << (i == N ? "\n" : " ");
    }
    for (int i = 2; i <= N; ++i) {
        cout << (rng() % (i - 1) + 1) << " " << i << "\n";
    }
}

int main(int argc, char* argv[]) {
    int N = 100000;
    string type = "star";
    if (argc > 1) type = argv[1];
    if (argc > 2) N = stoi(argv[2]);
    if (type == "bamboo") print_bamboo(N);
    else if (type == "dense") print_dense(N);
    else print_star(N);
    return 0;
}
