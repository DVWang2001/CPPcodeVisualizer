#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide {n} @tts [next] 我們要找 12 的所有因數，先把 n 設為 {n} @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide {sum} @tts [next] 宣告 sum，用來累加所有因數，初值是 {sum} @layout sidebar:50 open:container close:locals
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個空向量 factors，用來記錄找到的因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @tts [next] 開始一列一列檢查 | @2 [next] 這一輪檢查完了，看還有沒有下一輪
        if (n % i == 0) {  //@ @guide {i} @tts [next] 檢查 {i} 是不是 n 的因數 | @2 [next] 判斷 {i} 是否整除 n
            sum += i;      //@ @guide {sum} @tts [next] {i} 是因數，把它加進 sum，sum 變成 {sum} @layout sidebar:55 open:container close:locals
            factors.push_back(i); //@ @guide {factors} @tts [next] 同時把 {i} 放進 factors 尾端 @layout sidebar:55 open:container close:locals
        }
    }
    return 0;           //@ @guide {sum} {factors} @tts [continue] 所有因數都找完了，總和是 {sum}，因數清單是 {factors} @layout sidebar:60 open:container close:locals
}