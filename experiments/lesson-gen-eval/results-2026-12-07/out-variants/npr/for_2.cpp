#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide [初始化#blue] n={n} @tts [next] 我們要找 12 的所有因數，先把目標數字 n 設為 {n} @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] 因數總和 sum 先歸零 @layout sidebar:50 open:container close:locals
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個空向量 factors，用來記錄找到的因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：從 1 開始逐一檢查 @tts [next] 開始從 1 到 n 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看看還有沒有下一個數字 @layout sidebar:50 open:container close:locals
        if (n % i == 0) {  //@ @guide 判斷：n % i == 0？ @tts [next] 檢查 n 除以 i 是否整除，也就是 i 是不是 n 的因數 | @2 [next] 判斷結果已經很熟悉，直接跳過 @layout sidebar:50 open:container close:locals
            sum += i;      //@ @guide sum={sum} @tts [next] i 是因數，把 {i} 加進總和，sum 變成 {sum} @layout sidebar:50 open:container close:locals
            factors.push_back(i);  //@ @guide {factors} @tts [next] 把 {i} 放進因數向量，目前 factors 裡面是 {factors} @layout sidebar:55 open:container close:locals
        }
    }
    return 0;           //@ @guide 最終結果：sum={sum}，因數有 {factors} @tts [continue] 所有因數都找完了，總和是 {sum}，程式結束 @layout sidebar:60 open:container close:locals
}