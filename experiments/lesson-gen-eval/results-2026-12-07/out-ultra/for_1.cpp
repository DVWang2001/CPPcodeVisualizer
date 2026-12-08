#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide 宣告 n = {n} @tts [next] 我們要找出 {n} 的所有因數，並計算它們的總和 @layout sidebar:40 open:container,callgraph
    int sum = 0;        //@ @guide 宣告 sum = {sum}，用來累加因數 @tts [next] 先把總和 sum 設為 0 @layout sidebar:40 open:container
    vector<int> factors; //@ @tts [next] 再宣告一個向量 factors，準備收集找到的因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：i 從 1 遞增到 {n} @tts [next] 開始迴圈，i 從 1 跑到 {n} | @2 [next] 這一輪檢查結束，看還有沒有下一個 i @layout sidebar:55 open:container
        if (n % i == 0) {  //@ @guide 判斷 {n} % {i} == 0 @tts [next] 檢查 {i} 是不是 {n} 的因數 | @2 [next] {i} 不是因數，跳過 @layout sidebar:55 open:container
            sum += i;      //@ @guide sum 累加 {i} → sum = {sum} @tts [next] {i} 是因數，加到 sum，目前 sum = {sum} @layout sidebar:55 open:container
            factors.push_back(i);  //@ @guide factors 加入 {i} → {factors} @tts [next] 同時把 {i} 放進 factors 向量尾端 @layout sidebar:55 open:container pop:factors
        }
    }
    return 0;           //@ @guide 程式結束，最終 sum = {sum}，factors = {factors} @tts [continue] 迴圈結束，{n} 的所有因數是 {factors}，總和是 {sum}，程式結束 @layout sidebar:60 open:container,watch_table
}