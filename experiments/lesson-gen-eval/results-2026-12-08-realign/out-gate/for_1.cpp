#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們先宣告 n，把它設為 12，這就是要找因數的數字 @layout sidebar:50 open:container
    int sum = 0;        //@ @guide sum={sum} @tts [next] 接著宣告 sum，用來累加所有因數，初始值是 0 @layout sidebar:50 open:container
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個空向量 factors，用來記錄找到的因數 @layout sidebar:55 open:container
    for (int i = 1; i <= n; i++) { //@ @tts [next] 開始一個迴圈，從 1 到 n，逐一檢查每個數字是不是因數 | @2 [next] 這一輪檢查完了，看看還有沒有下一個數字要檢查
        if (n % i == 0) { //@ @tts [next] 檢查 n 除以 i 是否整除，也就是 i 是不是 n 的因數 | @2 [next] 判斷完畢，看看這個數字是不是因數
            sum += i;     //@ @guide sum={sum} @tts [next] i 是因數，把它加進 sum @layout sidebar:55 open:container
            factors.push_back(i); //@ @guide {factors} @tts [next] 同時把 i 放進 factors 向量裡 @layout sidebar:55 open:container
        }
    }
    return 0;           //@ @guide 最終結果：sum={sum}，因數有 {factors} @tts [continue] 迴圈結束，sum 就是所有因數的總和，factors 裡記錄了所有因數 @layout sidebar:60 open:container close:locals
}