#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;  //@ @guide 宣告變數 n，值為 {n} @tts [next] 宣告變數 n，值為 {n} @layout sidebar:40 open:container
    int sum = 0;  //@ @guide 宣告變數 sum，值為 {sum} @tts [next] 宣告變數 sum，值為 {sum} @layout sidebar:40 open:container
    vector<int> factors;  //@ @guide 目前向量內容：{factors} @tts [next] 目前向量內容為空 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide 開始檢查因數迴圈，目前 i={i} @tts [next] 開始檢查因數迴圈，目前 i={i} @layout sidebar:50 open:container
        if (n % i == 0) {  //@ @tts [next] 檢查 n 是否能被 i 整除 @layout sidebar:50 open:container
            sum += i;  //@ @guide 更新 sum，新值為 {sum} @tts [next] 更新 sum，新值為 {sum} @layout sidebar:50 open:container
            factors.push_back(i);  //@ @guide 將 i 加入向量，目前 {factors} @tts [next] 將 i 加入向量，目前 {factors} @layout sidebar:55 open:container
        }
    }
    return 0;  //@ @guide 迴圈結束，最終 sum={sum}，factors={factors} @tts [continue] 迴圈結束，繼續執行 @layout sidebar:60 open:watch_table
}