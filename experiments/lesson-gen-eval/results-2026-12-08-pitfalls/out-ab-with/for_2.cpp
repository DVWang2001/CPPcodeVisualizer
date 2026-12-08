#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找 n 的所有因數，先設 n={n} @layout sidebar:50 open:container
    int sum = 0;        //@ @guide sum={sum} @tts [next] 宣告 sum，用來累加所有因數，初始值是 {sum} @layout sidebar:50 open:container
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個空向量 factors，用來記錄找到的因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：i={i} @tts [next] 開始從 1 到 n 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看還有沒有下一個數字 @layout sidebar:50 open:container
        if (n % i == 0) {           //@ @guide i={i} n={i} @tts [next] 檢查 i={i} 是否是 n 的因數，也就是看 n 除以 i 有沒有餘數 | @2 [next] 繼續判斷下一個 i={i} @layout sidebar:50 open:container
            sum += i;               //@ @guide sum={sum} i={i} @tts [next] i={i} 是因數，把它加進 sum，sum 變成 {sum} @layout sidebar:50 open:container
            factors.push_back(i);   //@ @guide {factors} @tts [next] 把因數 i={i} 記錄進 factors 向量 @layout sidebar:55 open:container close:locals
        }
    }
    return 0;                     //@ @guide sum={sum} {factors} @tts [continue] 所有因數加總完成，總和是 {sum} @layout sidebar:60 open:container close:locals
}