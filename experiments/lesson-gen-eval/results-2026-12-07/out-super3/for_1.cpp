#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找 n 的所有因數，先設 n={n} @layout sidebar:50 open:container
    int sum = 0;        //@ @guide sum={sum} @tts [next] 宣告 sum，用來累加所有因數，初值是 {sum} @layout sidebar:50 open:container
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個向量 factors，用來記錄找到的因數 @layout sidebar:55 open:container
    for (int i = 1; i <= n; i++) {  //@ @tts [next] 開始從 1 到 {n} 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看還有沒有下一個數字 @layout sidebar:50 open:container
        if (n % i == 0) {  //@ @guide {i} @tts [next] 檢查 {n} 除以 {i} 有沒有餘數 | @2 [next] 繼續判斷下一個數字 @layout sidebar:50 open:container
            sum += i;      //@ @guide sum={sum} @tts [next] {i} 是因數，把它加進 sum，sum 變成 {sum} @layout sidebar:50 open:container
            factors.push_back(i); //@ @guide {factors} @tts [next] 同時把 {i} 放進 factors 向量 @layout sidebar:55 open:container
        }
    }
    return 0;           //@ @guide sum={sum} {factors} @tts [continue] 所有因數都找完了，總和是 {sum}，因數清單是 {factors} @layout sidebar:60 open:container close:locals
}