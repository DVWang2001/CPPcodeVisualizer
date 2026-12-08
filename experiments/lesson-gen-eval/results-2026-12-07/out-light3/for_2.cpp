#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;
    int sum = 0;
    vector<int> factors;
    for (int i = 1; i <= n; i++) {
        if (n % i == 0) {
            sum += i;
            factors.push_back(i);
        }
    }
    return 0;
}