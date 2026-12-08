#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide {n} @tts [next] 我們宣告 n，給它初始值 {n}，這是要檢查的數字 @layout sidebar:50 open:locals
    int sum = 0;        //@ @guide {sum} @tts [next] 接著宣告 sum，初始值是 {sum}，用來累加所有因數 @layout open:locals
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個整數向量 factors，用來存放找到的因數 @layout sidebar:55 open:container,locals
    for (int i = 1; i <= n; i++) {  //@ @guide {i} {n} @tts [next] 開始從 1 到 {n} 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看看還有沒有下一個數字 @layout open:locals
        if (n % i == 0) {  //@ @guide {i} @tts [next] 檢查 {i} 是否是 {n} 的因數，也就是看 n 除以 i 餘不等於 0 | @2 [next] 繼續檢查下一個數字 @layout open:locals
            sum += i;      //@ @guide {sum} {i} @tts [next] {i} 是因數，把它加進 sum，sum 變成 {sum} @layout open:locals
            factors.push_back(i); //@ @guide {factors} {i} @tts [next] 同時把 {i} 放進 factors 裡面 @layout sidebar:55 open:container,locals
        }
    }
    return 0;            //@ @guide {sum} {factors} @tts [continue] 檢查完全部數字，總和是 {sum}，找到的因數有 {factors}，程式結束 @layout sidebar:60 open:watch_table close:container
}                    //@ @guide {sum} {factors} @tts [continue] main 函式執行完畢 @layout sidebar:60 open:watch_table