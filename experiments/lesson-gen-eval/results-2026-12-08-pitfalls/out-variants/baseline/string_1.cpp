#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide {left} @tts [next] 宣告 left，從字串最左端開始，初始值為 {left} @layout sidebar:50 open:locals
    int right = s.length() - 1;  //@ @guide {right} @tts [next] 宣告 right，從字串最右端開始，初始值為 {right} @layout sidebar:50 open:locals
    
    while (left < right) {  //@ @guide {left} {right} @tts [next] 檢查迴圈條件 left < right，目前 left={left}，right={right} | @2 [next] 回到迴圈條件，left={left}，right={right} @layout sidebar:50 open:locals
        if (s[left] != s[right]) {  //@ @guide {s[left]} {s[right]} @tts [next] 比對兩端字元 s[{left}] 與 s[{right}] @layout sidebar:50 open:locals
            return false;  //@ @guide {s[left]} {s[right]} @tts [next] 兩端字元不同，不是回文，回傳 false @layout sidebar:50 open:locals
        }
        left++;  //@ @guide {left} @tts [next] left 向右移動一位，現在 left={left} @layout sidebar:50 open:locals
        right--;  //@ @guide {right} @tts [next] right 向左移動一位，現在 right={right} @layout sidebar:50 open:locals
    }
    return true;  //@ @guide {left} {right} @tts [next] 迴圈結束，所有字元配對成功，回傳 true @layout sidebar:50 open:locals
}  //@ @tts [continue] isPalindrome 執行完畢，回到 main @layout sidebar:40 open:callgraph

int main() {
    string s;  //@ @guide {s} @tts [next] 宣告字串 s，準備讀取輸入 @layout sidebar:50 open:locals
    while (cin >> s) {  //@ @guide {s} @tts [next] 讀入字串 s={s} | @2 [next] 讀入下一個字串 s={s} @layout sidebar:50 open:locals
        if (isPalindrome(s)) cout << "Yes" << endl;  //@ @guide [isPalindrome#blue] {s} @tts [step-in] 準備呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 | @2 [next] isPalindrome(s) 傳回結果，根據結果輸出 @layout sidebar:50 open:callgraph,locals
        else cout << "No" << endl;  //@ @guide {s} @tts [next] isPalindrome(s) 傳回 false，輸出 No @layout sidebar:50 open:locals
    }
    return 0;  //@ @tts [next] main 函式執行完畢，程式結束 @layout sidebar:40 open:watch_table
}  //@ @tts [continue] 程式已結束 @layout sidebar:40