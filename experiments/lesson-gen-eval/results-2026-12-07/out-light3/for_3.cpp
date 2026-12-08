#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;  //@ @guide 宣告變數 n，值為 {n} @tts [next] 宣告變數 n，值為 {n} @layout sidebar:40 open:container
    int sum = 0;  //@ @guide 宣告變數 sum，值為 {sum} @tts [next] 宣告變數 sum，值為 {sum} @layout sidebar:40 open:container
    vector<int> factors;  //@ @guide 目前向量內容：{factors} @tts [next] 目前向量內容為空 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide 目前迴圈變數 i 為 {i} @tts [next] 開始迴圈，i 為 {i} @layout sidebar:50 open:container
        if (n % i == 0) {  //@ @tts [next] 檢查 n % i 是否等於 0 @layout sidebar:50 open:container
            sum += i;  //@ @guide 更新 sum，新值為 {sum} @tts [next] 將 i 加到 sum，現在 sum 是 {sum} @layout sidebar:50 open:container
            factors.push_back(i);  //@ @tts [next] 將 i 加入向量尾端 @layout sidebar:50 open:container
        }
    }
    return 0;  //@ @tts [continue] 主程式結束，直接繼續執行 @layout sidebar:60 open:watch_table
}