#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [函式入口#blue] s={s} @tts [step-in] 進入 isPalindrome，字串是 {s}，left 還沒初始化 | @2 [next] 再次進入，，right={right} @layout sidebar:50 open:callgraph close:locals
    int right = s.length() - 1;   //@ @guide s={s} left={left} right={right} @tts [next] right 設為字串長度減一，現在是 {right}，left 已經是 {left} @layout sidebar:50 open:callgraph close:locals
    
    while (left < right) {   //@ @guide left={left} right={right} s[left]={s[left]} s[right]={s[right]} @tts [next] 檢查 left < right，目前 left={left}，right={right} | @2 [next] 繼續檢查，left={left}，right={right} @layout sidebar:50 open:callgraph close:locals
        if (s[left] != s[right]) {   //@ @guide s[left]={s[left]} s[right]={s[right]} @tts [next] 比較 s[left]={s[left]} 與 s[right]={s[right]} | @2 [next] 比較 s[left]={s[left]} 與 s[right]={s[right]} @layout sidebar:50 open:callgraph close:locals
            return false;   //@ @guide [不對稱#red] s[left]={s[left]} s[right]={s[right]} @tts [next] s[left]={s[left]} 與 s[right]={s[right]} 不相等，不是回文，回傳 false @layout sidebar:50 open:callgraph close:locals
        }
        left++;   //@ @guide left={left} right={right} @tts [next] left 往右移一格，現在是 {left} @layout sidebar:50 open:callgraph close:locals
        right--;   //@ @guide left={left} right={right} @tts [next] right 往左移一格，現在是 {right} @layout sidebar:50 open:callgraph close:locals
    }
    return true;   //@ @guide [回文#green] 回傳 true ← 左右指標相遇，所有字都配對成功 @tts [next] 左右指標相遇，沒有發現不相等的字，回傳 true @layout sidebar:50 open:callgraph close:locals
}

int main() {
    string s;   //@ @guide s={s} @tts [next] 宣告字串 s @layout sidebar:40 open:callgraph close:locals
    while (cin >> s) {   //@ @tts [continue] @layout sidebar:40 open:callgraph close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 呼叫 isPalindrome({s})，看看是不是回文 | @2 [step-in] 再次呼叫 isPalindrome({s}) @layout sidebar:50 open:callgraph close:locals
        else cout << "No" << endl;   //@ @guide s={s} @tts [next] 不是回文，輸出 No @layout sidebar:50 open:callgraph close:locals
    }
    return 0;   //@ @tts [continue] @layout sidebar:40 open:callgraph close:locals
}