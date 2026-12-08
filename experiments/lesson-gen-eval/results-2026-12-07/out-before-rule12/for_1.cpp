#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找 {n} 的所有因數，並把它們加起來 @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] 先宣告 sum，初始值是 {sum}，用來累加所有因數 @layout sidebar:50 open:container close:locals
    vector<int> factors; //@ @guide {factors} @tts [next] 這個向量用來紀錄找到的因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：逐一檢查 1 到 {n} @tts [next] 開始一個一個檢查 | @2 [next] 這一輪檢查完了，看還有沒有下一個數字 @layout sidebar:55 open:container close:locals
        if (n % i == 0) {  //@ @guide 判斷：{n} 能不能被 {i} 整除 @tts [next] 檢查 {n} 除以 {i} 有沒有餘數 | @2 [next] 這個條件已經判斷過，繼續下一個 @layout sidebar:55 open:container close:locals
            sum += i;      //@ @guide sum={sum} @tts [next] {i} 是因數，把它加進 sum，現在 sum={sum} @layout sidebar:55 open:container close:locals
            factors.push_back(i); //@ @guide {factors} @tts [next] 把 {i} 放進因數向量尾端 @layout sidebar:55 open:container close:locals
        }
    }
    return 0;           //@ @guide 最終結果：sum={sum}，因數有 {factors} @tts [continue] 所有因數都找完了，總和是 {sum} @layout sidebar:60 open:container close:locals
}