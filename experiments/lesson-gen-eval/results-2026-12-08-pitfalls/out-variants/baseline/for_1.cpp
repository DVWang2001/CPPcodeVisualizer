#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;  //@ @guide n={n} @tts [next] 我們先設定 n 等於 {n}，這就是要找因數的目標數字 @layout sidebar:50 open:locals
    int sum = 0;  //@ @guide sum={sum} @tts [next] 接著宣告 sum，初始值是 {sum}，用來累加因數總和 @layout sidebar:50 open:locals
    vector<int> factors;  //@ @guide {factors} @tts [next] 建立一個空向量 factors，用來記錄找到的因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide i={i} n={n} @tts [next] 開始從 1 到 {n} 逐一檢查每個數字 i={i} | @2 [next] 這一圈結束，檢查條件是否仍然成立 @layout sidebar:50 open:container,locals
        if (n % i == 0) {  //@ @guide i={i} n={n} @tts [next] 檢查 {n} 除以 {i} 是否整除，也就是 {i} 是不是 {n} 的因數 @layout sidebar:50 open:container,locals
            sum += i;  //@ @guide sum={sum} i={i} @tts [next] {i} 是因數，把它加進 sum，sum 變成 {sum} @layout sidebar:55 open:container close:locals
            factors.push_back(i);  //@ @guide {factors} i={i} @tts [next] 把 {i} 放進 factors 陣列，目前內容是 {factors} @layout sidebar:55 open:container close:locals
        }
    }
    return 0;  //@ @tts [next] 程式跑完了，回傳 0 給作業系統 @layout sidebar:60 open:watch_table
}  //@ @tts [continue] main 執行完畢，程式結束 @layout sidebar:60 open:watch_table