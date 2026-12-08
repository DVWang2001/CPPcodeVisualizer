#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找 12 的所有因數，先把 n 設為 12 @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] sum 用來累加所有因數，初始為 0
    vector<int> factors; //@ @guide {factors} @tts [next] factors 用來記錄找到的每一個因數 @layout open:container
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：逐一檢查 1 到 {n} @tts [next] 開始從 1 到 {n} 逐一檢查 | @2 [next] 這一輪檢查完了，看還有沒有下一個數字
        if (n % i == 0) {  //@ @guide {i} @tts [next] 檢查 {i} 是否是 {n} 的因數 | @2 [next] 繼續檢查下一個數字
            sum += i;      //@ @guide sum={sum} @tts [next] {i} 是因數，加進 sum，現在 sum={sum}
            factors.push_back(i);  //@ @guide {factors} @tts [next] 把 {i} 記錄進因數清單，現在是 {factors}
        }
    }
    return 0;           //@ @guide sum={sum} {factors} @tts [next] 所有因數都找完了，總和是 {sum}，因數清單是 {factors} @layout open:container close:locals
}