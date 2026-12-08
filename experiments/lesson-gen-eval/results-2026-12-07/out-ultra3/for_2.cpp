#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找出 12 的所有因數，先宣告 n 等於 12 @layout sidebar:40 open:container
    int sum = 0;        //@ @guide sum={sum} @tts [next] 宣告 sum 為 0，用來累加所有因數 @layout sidebar:40 open:container
    vector<int> factors; //@ @guide 目前向量內容：{factors} @tts [next] 宣告一個空向量 factors，用來儲存找到的因數 @layout sidebar:55 open:container
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：i 從 1 遞增到 {n} @tts [next] 開始迴圈，i 從 1 開始一路檢查到 {n} | @2 [next] 這一輪檢查結束，看還有沒有下一個 i @layout sidebar:55 open:container
        if (n % i == 0) {  //@ @guide 判斷 {n} % {i} == 0 @tts [next] 檢查 {i} 是不是 {n} 的因數，也就是 {n} 除以 {i} 餘數是否為 0 @layout sidebar:55 open:container
            sum += i;      //@ @guide sum 累加 {i} → sum={sum} @tts [next] {i} 是因數，加到 sum 裡，目前 sum 變成 {sum} @layout sidebar:55 open:container
            factors.push_back(i);  //@ @guide 向量加入 {i} → {factors} @tts [next] 同時把 {i} 放進 factors 向量尾端，目前向量內容：{factors} @layout sidebar:55 open:container
        }
    }
    return 0;           //@ @guide 程式結束，總和 sum={sum}，因數個數 {factors.size()} @tts [continue] 迴圈結束，所有因數找完了，總和是 {sum}，共有 {factors.size()} 個因數，程式結束 @layout sidebar:60 open:container
}