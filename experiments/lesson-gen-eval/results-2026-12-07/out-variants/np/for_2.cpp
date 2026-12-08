#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找 12 的所有因數，先把 n 設為 {n} @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] 總和 sum 先歸零，等一下會把每個因數加進去
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個空向量 factors，用來記錄找到的因數
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：從 1 開始逐一檢查 @tts [next] 開始從 1 到 {n} 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看還有沒有下一個數字
        if (n % i == 0) {  //@ @guide 檢查 n % i == 0 @tts [next] 檢查 {n} 除以 {i} 有沒有餘數 | @2 [next] 繼續判斷下一個數字
            sum += i;      //@ @guide sum={sum} @tts [next] {i} 是因數，把它加進總和 sum @layout pop:factors
            factors.push_back(i);  //@ @guide {factors} @tts [next] 把 {i} 記錄進因數向量 @layout pop:factors
        }
    }
    return 0;           //@ @guide 最終結果：sum={sum}，因數有 {factors} @tts [continue] 所有因數都找完了，總和是 {sum}，因數列表是 {factors} @layout sidebar:60 open:watch_table
}