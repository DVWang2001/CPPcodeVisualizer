#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們先把 n 設為 12，要找 12 的所有因數 @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] sum 用來累加所有因數，目前是 0
    vector<int> factors; //@ @guide {factors} @tts [next] factors 這個向量會裝所有找到的因數 @layout sidebar:55 open:container
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：從 1 開始逐一檢查 @tts [next] 開始從 1 到 n 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看還有沒有下一個數字
        if (n % i == 0) {  //@ @guide 判斷 i 是否為 n 的因數 @tts [next] 判斷 n 除以 i 是否整除 | @2 [next] 繼續判斷下一個 i
            sum += i;      //@ @guide sum={sum} @tts [next] i 是因數，把 {i} 加進 sum，sum 變成 {sum}
            factors.push_back(i);  //@ @guide {factors} @tts [next] 同時把 {i} 放進 factors 裡面
        }
    }
    return 0;           //@ @guide 最終結果：sum={sum}，factors={factors} @tts [continue] 迴圈結束，sum 是所有因數的總和，factors 裡面是所有因數 @layout sidebar:60 open:container close:locals
}