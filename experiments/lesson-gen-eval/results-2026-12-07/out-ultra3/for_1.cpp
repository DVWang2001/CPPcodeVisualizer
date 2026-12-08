#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找出 {n} 的所有因數，並計算它們的總和 @layout sidebar:40 open:container,callgraph
    int sum = 0;        //@ @guide sum={sum} @tts [next] 宣告 sum 變數，初始值為 0，用來累加因數
    vector<int> factors; //@ @guide 目前向量內容：{factors} @tts [next] 宣告一個向量 factors，用來儲存找到的因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：從 1 到 {n} 逐一檢查 @tts [next] 開始從 1 檢查到 {n} | @2 [next] 這一輪檢查結束，看還有沒有下一個數字
        if (n % i == 0) {  //@ @guide 判斷 {i} 是否為 {n} 的因數 @tts [next] 檢查 {i} 能不能整除 {n}
            sum += i;      //@ @guide sum 累加 {i} → sum={sum} @tts [next] {i} 是因數，加到 sum，目前總和是 {sum}
            factors.push_back(i);  //@ @guide 向量加入 {i} → {factors} @tts [next] 同時把 {i} 放進 factors 向量尾端
        }
    }
    return 0;           //@ @guide 程式結束，因數總和 sum={sum}，因子列表 {factors} @tts [continue] 迴圈結束，所有因數找完了，總和是 {sum}，因子列表是 {factors} @layout sidebar:60 open:watch_table
}