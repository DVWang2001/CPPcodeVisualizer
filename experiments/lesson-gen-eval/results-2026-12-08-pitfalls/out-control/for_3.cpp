#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們要找 12 的所有因數，先把 n 設為 {n} @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] 因數總和 sum 先歸零 @layout sidebar:50 open:container close:locals
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個空向量 factors，用來裝找到的因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：i={i} @tts [next] 開始從 1 到 {n} 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看還有沒有下一個數字 @layout sidebar:50 open:container close:locals
        if (n % i == 0) {  //@ @guide i={i} n={i} @tts [next] 判斷 {n} 能不能被 {i} 整除 | @2 [next] 繼續判斷下一個數字 @layout sidebar:50 open:container close:locals
            sum += i;      //@ @guide sum={sum} i={i} @tts [next] {i} 是因數，把它加進總和，sum 變成 {sum} @layout sidebar:50 open:container close:locals
            factors.push_back(i); //@ @guide {factors} @tts [next] 同時把 {i} 放進 factors 向量裡 @layout sidebar:55 open:container close:locals
        }
    }
    return 0;           //@ @guide sum={sum} {factors} @tts [continue] 所有因數加總完畢，總和是 {sum}，因數清單是 {factors} @layout sidebar:60 open:container close:locals
}