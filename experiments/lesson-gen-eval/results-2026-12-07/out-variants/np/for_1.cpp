#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找 n 的所有因數，先把 n 設為 {n} @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] 宣告 sum，用來累加所有因數，初值是 {sum} @layout sidebar:50 open:container close:locals
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個空向量 factors，用來記錄找到的因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：從 1 開始逐一檢查 @tts [next] 開始從 1 到 {n} 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看還有沒有下一個數字 @layout sidebar:50 open:container close:locals
        if (n % i == 0) {  //@ @guide 判斷：n 能否被 {i} 整除 @tts [next] 檢查 {n} 能不能被 {i} 整除 | @2 [next] 判斷完畢，看是否進入 if 區塊 @layout sidebar:50 open:container close:locals
            sum += i;      //@ @guide sum={sum} @tts [next] {i} 是因數，把它加進 sum，sum 變成 {sum} @layout sidebar:50 open:container close:locals
            factors.push_back(i); //@ @guide {factors} @tts [next] 把 {i} 放進 factors 尾端 @layout sidebar:55 open:container close:locals
        }
    }
    return 0;           //@ @guide 最終結果：sum={sum}，factors={factors} @tts [next] 所有因數都找完了，總和是 {sum}，因數清單是 {factors} @layout sidebar:60 open:container close:locals
}