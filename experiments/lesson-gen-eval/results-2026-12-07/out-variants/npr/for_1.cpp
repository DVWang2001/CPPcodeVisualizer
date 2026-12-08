#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找 12 的所有因數，先把 n 設為 {n} @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] sum 用來累加所有因數，初始值是 {sum} @layout sidebar:50 open:container close:locals
    vector<int> factors; //@ @guide {factors} @tts [next] factors 用來記錄找到的因數，目前是空的 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide i={i} @tts [next] 開始從 1 到 {n} 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看看還有沒有下一個數字 @layout sidebar:50 open:container close:locals
        if (n % i == 0) {  //@ @guide i={i} n={n} @tts [next] 檢查 {n} 除以 {i} 有沒有餘數 | @2 [next] 繼續判斷下一個數字 @layout sidebar:50 open:container close:locals
            sum += i;      //@ @guide sum={sum} i={i} @tts [next] {i} 是因數，加進 sum，sum 變成 {sum} @layout sidebar:50 open:container close:locals
            factors.push_back(i);  //@ @guide {factors} @tts [next] 把 {i} 放進因數陣列，目前因數有 {factors} @layout sidebar:55 open:container close:locals
        }
    }
    return 0;           //@ @guide sum={sum} {factors} @tts [continue] 所有因數都找完了，總和是 {sum}，因數分別是 {factors} @layout sidebar:60 open:container close:locals
}