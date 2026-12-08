#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找 {n} 的所有因數 @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] 先把總和 sum 歸零
    vector<int> factors;  //@ @guide {factors} @tts [next] 準備一個空向量來存放找到的因數
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：從 1 開始逐一檢查 @tts [next] 開始從 1 到 {n} 逐一檢查 | @2 [next] 這一輪檢查完了，看還有沒有下一個數字
        if (n % i == 0) {  //@ @guide {i} @tts [next] 檢查 {n} 除以 {i} 有沒有餘數 | @2 [next] 繼續判斷下一個數字
            sum += i;    //@ @guide sum={sum} @tts [next] {i} 是因數，把它加進總和 @layout pop:factors
            factors.push_back(i);  //@ @guide {factors} @tts [next] 同時把 {i} 放進因數向量 @layout pop:factors
        }
    }
    return 0;           //@ @guide 最終總和 sum={sum} @tts [continue] 所有因數都找完了，總和是 {sum} @layout sidebar:60 open:watch_table close:container
}