#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [回文檢查#blue] left={left} right={right} @tts [next] 進入 isPalindrome，先把左右指標設到兩端 @layout sidebar:50 open:callgraph close:locals
    int right = s.length() - 1;   //@ @guide [回文檢查#blue] left={left} right={right} @tts [next] right 指到字串最後一個字元，索引是 {right}
    
    while (left < right) {      //@ @guide [回文檢查#blue] left={left} right={right} s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 檢查 left<right，目前 left={left}，right={right} | @2 [next] 左右指標相遇或交錯，迴圈結束 @layout sidebar:55 open:container close:locals
        if (s[left] != s[right]) {      //@ @guide [回文檢查#blue] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比較兩端字元：s[{left}] 與 s[{right}] | @2 [next] 左右指標已經相遇，不再比較 @layout sidebar:55 open:container close:locals
            return false;   //@ @guide [回文檢查#blue] 回傳 false ← 兩端字元不相等 @tts [next] 兩端字元不同，這不是回文，回傳 false @layout sidebar:50 open:callgraph close:locals
        }
        left++;     //@ @guide [回文檢查#blue] left={left} right={right} @tts [next] 左指標右移，left 變成 {left} @layout sidebar:55 open:container close:locals
        right--;    //@ @guide [回文檢查#blue] left={left} right={right} @tts [next] 右指標左移，right 變成 {right} @layout sidebar:55 open:container close:locals
    }
    return true;    //@ @guide [回文檢查#blue] 回傳 true ← 所有對稱字元都相等 @tts [next] 左右指標相遇，沒有發現不相等的字元，這是回文，回傳 true @layout sidebar:50 open:callgraph close:locals
}

int main() {
    string s;       //@ @guide [主程式#green] s={s} @tts [next] 進入 main，準備讀入字串 @layout sidebar:40 open:callgraph close:locals
    while (cin >> s) {      //@ @guide [主程式#green] s={s} @tts [next] 讀入字串，s={s} | @2 [next] 繼續讀下一個字串，s={s} @layout sidebar:40 open:callgraph close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;     //@ @guide [主程式#green] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 | @2 [step-in] 再次呼叫 isPalindrome(s)，s={s} @layout sidebar:50 open:callgraph close:locals
        else cout << "No" << endl;      //@ @guide [主程式#green] s={s} @tts [next] isPalindrome 回傳 false，輸出 No @layout sidebar:40 open:callgraph close:locals
    }
    return 0;   //@ @guide [主程式#green] 程式結束 @tts [continue] 沒有更多輸入，主程式結束 @layout sidebar:40 open:callgraph close:locals
}