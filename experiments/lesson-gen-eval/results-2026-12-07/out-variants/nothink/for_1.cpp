#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找 n 的所有因數，n={n} @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] 先把 sum 歸零，準備累加所有因數
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個向量 factors，用來記錄找到的因數
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：從 1 檢查到 n @tts [next] 開始從 1 到 n 逐一檢查 | @2 [next] 這一輪檢查完了，看還有沒有下一個 i
        if (n % i == 0) {  //@ @guide i={i} n={i} @tts [next] 檢查 n 能不能被 i 整除 | @2 [next] 繼續判斷下一個 i
            sum += i;      //@ @guide sum={sum} @tts [next] i 是因數，把 {i} 加進 sum，sum 變成 {sum} @layout pop:factors
            factors.push_back(i);  //@ @guide {factors} @tts [next] 把 {i} 放進 factors 尾端 @layout pop:factors
        }
    }
    return 0;           //@ @guide 因數總和 sum={sum} @tts [continue] 所有因數都找完了，總和是 {sum} @layout sidebar:60 open:watch_table
}