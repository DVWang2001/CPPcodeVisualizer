#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide {n} @tts [next] 宣告 n，給它一個固定值 {n}，我們要找 n 的所有因數並加總 @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide {sum} @tts [next] 宣告 sum，初始值為 {sum}，用來累加所有因數 @layout sidebar:50 open:container close:locals
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個空向量 factors，用來記錄找到的因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide {i} @tts [next] 開始從 1 到 {n} 逐一檢查每個數字 i | @2 [next] 這一輪檢查完了，看看還有沒有下一個 i @layout sidebar:50 open:container close:locals
        if (n % i == 0) {  //@ @guide {i} @tts [next] 檢查 {n} 除以 {i} 是否整除，也就是 {i} 是不是 {n} 的因數 | @2 [next] 判斷完畢，看看這個 i 符不符合 @layout sidebar:50 open:container close:locals
            sum += i;      //@ @guide {sum} @tts [next] {i} 是因數，把它加進 sum，sum 變成 {sum} @layout sidebar:50 open:container close:locals
            factors.push_back(i);  //@ @guide {factors} @tts [next] 同時把 {i} 放進 factors 向量裡，紀錄這個因數 @layout sidebar:55 open:container close:locals
        }
    }
    return 0;           //@ @guide {sum} {factors} @tts [next] 迴圈結束，所有因數加總後的結果是 {sum}，因數清單是 {factors} @layout sidebar:60 open:container close:locals
}