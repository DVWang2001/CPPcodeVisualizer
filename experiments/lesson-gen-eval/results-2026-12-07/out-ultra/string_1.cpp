#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;  //@ @guide 初始化左指標 {left} @tts [next] 宣告左指標 left，初值為 {left} @layout sidebar:40 open:callgraph
    int right = s.length() - 1;  //@ @guide 初始化右指標 {right} @tts [next] 宣告右指標 right，初值為 {right} @layout sidebar:40 open:callgraph
    
    while (left < right) {  //@ @guide 迴圈條件：left={left} < right={right} @tts [next] 檢查 left < right，目前 left={left}，right={right} | @2 [next] 繼續檢查 left={left} < right={right} @layout sidebar:50 open:container
        if (s[left] != s[right]) {  //@ @guide 比較 s[{left}]={s[left]} 與 s[{right}]={s[right]} @tts [next] 比較兩端字元：s[{left}]={s[left]}，s[{right}]={s[right]} | @2 [next] 再次比較 s[{left}]={s[left]}，s[{right}]={s[right]} @layout sidebar:50 open:container
            return false;  //@ @guide 字元不同，回傳 false @tts [step-out] 字元不同，不是回文，直接回傳 false @layout sidebar:40 open:callgraph
        }
        left++;  //@ @guide 左指標右移 {left} @tts [next] 左指標右移，left={left} @layout sidebar:50 open:container
        right--;  //@ @guide 右指標左移 {right} @tts [next] 右指標左移，right={right} @layout sidebar:50 open:container
    }
    return true;  //@ @guide 迴圈結束，所有字元對稱，回傳 true @tts [step-out] 迴圈結束，所有字元都對稱，回傳 true @layout sidebar:40 open:callgraph
}

int main() {
    string s;  //@ @guide 宣告字串 s @tts [next] 宣告字串 s，準備讀取輸入 @layout sidebar:30 open:callgraph
    while (cin >> s) {  //@ @guide 讀入字串 s={s} @tts [continue] 讀取輸入字串 @layout sidebar:30 open:callgraph
        if (isPalindrome(s)) cout << "Yes" << endl;  //@ @guide 呼叫 isPalindrome({s}) @tts [step-in] 呼叫 isPalindrome 檢查 {s} 是否為回文 @layout sidebar:50 open:callgraph,container
        else cout << "No" << endl;  //@ @guide 輸出結果 @tts [next] 輸出檢查結果 @layout sidebar:30 open:callgraph
    }
    return 0;  //@ @guide 程式結束 @tts [continue] 程式結束 @layout sidebar:30 open:callgraph
}