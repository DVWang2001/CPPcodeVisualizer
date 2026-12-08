#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們先宣告 n，並給它初值 {n} @layout sidebar:50 open:container,callgraph close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] 接著宣告 sum，初始值是 {sum} @layout sidebar:50 open:container,callgraph close:locals
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個空向量 factors，用來存放 n 的因數 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) { //@ @guide i={i} n={n} @tts [next] 開始遍歷 1 到 {n} 的每個整數 | @2 [next] 這一輪結束，看看還有沒有下一個 i @layout sidebar:50 open:container close:locals
        if (n % i == 0) { //@ @guide {n % i} @tts [next] 判斷 i 是否為 n 的因數，也就是看 n % i 是否等於 0 | @2 [next] 繼續判斷下一個 i，n % i = {n % i} @layout sidebar:50 open:container close:locals
            sum += i;     //@ @guide sum={sum} @tts [next] i 是因數，把 {i} 加進 sum，sum 變成 {sum} @layout sidebar:55 open:container close:locals
            factors.push_back(i); //@ @guide {factors} @tts [next] 同時把 {i} 放進 factors 向量尾端 @layout sidebar:55 open:container close:locals
        }
    }
    return 0;             //@ @guide sum={sum} {factors} @tts [next] 迴圈結束，因數總和是 {sum}，factors 裡面是 {factors} @layout sidebar:60 open:container,watch_table close:locals
}                         //@ @guide sum={sum} {factors} @tts [continue] 程式結束，最終答案是 sum = {sum} @layout sidebar:60 open:watch_table close:container