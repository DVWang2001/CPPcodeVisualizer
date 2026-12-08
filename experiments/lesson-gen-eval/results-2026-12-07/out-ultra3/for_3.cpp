#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide 宣告 n，設為 {n} @tts [next] 我們宣告 n，初值是 {n} @layout sidebar:40 open:container
    int sum = 0;        //@ @guide 宣告 sum，初值 {sum} @tts [next] 宣告 sum，初值為 0
    vector<int> factors; //@ @tts [next] 宣告一個空向量 factors，用來存放所有因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：i 從 1 到 {n} @tts [next] 開始一個迴圈，i 從 1 遞增到 {n} | @2 [next] 這一圈結束，看還有沒有下一個 i @layout sidebar:50 open:container
        if (n % i == 0) {  //@ @guide 判斷 {i} 是否為 {n} 的因數 @tts [next] 檢查 {i} 能不能整除 {n}
            sum += i;      //@ @guide sum 累加 {i} → {sum} @tts [next] {i} 是因數，sum 加上 {i}，目前 sum = {sum}
            factors.push_back(i);  //@ @guide factors 加入 {i} → {factors} @tts [next] 並把 {i} 放進 factors 尾端
        }
    }
    return 0;           //@ @guide 程式結束，sum = {sum}，factors = {factors} @tts [continue] 迴圈結束，所有因數找完了，總和是 {sum}，因素列表是 {factors} @layout sidebar:60 open:container
}