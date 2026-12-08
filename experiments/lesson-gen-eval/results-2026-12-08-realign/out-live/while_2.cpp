#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 宣告 n，初值是 {n} @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，準備紀錄數列 @layout sidebar:55 open:container
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把 n={n} 放進 sequence，這是數列的第一個數字 @layout sidebar:55 open:container
    while (n != 1) {   //@ @guide n={n} {sequence} @tts [next] 檢查 n 是否等於 1，目前 n 是 {n} | @2 [next] 這一圈結束，回來檢查 n={n}，還不等於 1，繼續下一圈 @layout sidebar:55 open:container
        if (n % 2 == 0) {  //@ @guide n={n} @tts [next] 判斷 n={n} 是否為偶數 | @2 [next] 回來再判斷一次，n={n} @layout sidebar:50 open:container
            n = n / 2;     //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 {n} | @2 [next] 又回來這裡，n={n} @layout sidebar:50 open:container
        } else {  //@ @guide n={n} @tts [next] n={n} 不是偶數，進入 else 分支 | @2 [next] 回來再判斷一次，n={n}，進入 else 分支 @layout sidebar:50 open:container
            n = 3 * n + 1; //@ @guide n={n} @tts [next] n 是奇數，算 3n+1，變成 {n} | @2 [next] 又回來這裡，n={n} @layout sidebar:50 open:container
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把新的 n={n} 加到 sequence 尾端 | @2 [next] 又加入一個數字，sequence={sequence} @layout sidebar:55 open:container
    }
    return 0;          //@ @guide {sequence} @tts [continue] n 已經等於 1，迴圈結束，數列完整顯示：{sequence} @layout sidebar:60 open:container close:locals
}