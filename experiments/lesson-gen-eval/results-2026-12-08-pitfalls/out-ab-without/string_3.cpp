#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 宣告左右指標，left 從 0 開始，right 從字串最後一個字開始 @layout sidebar:45 open:callgraph close:container
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 設為字串長度減 1，也就是最後一個字的索引 @layout sidebar:45 open:callgraph close:container
    
    while (left < right) {   //@ @guide [迴圈條件#green] left={left} right={right} @tts [next] 只要 left 小於 right，就繼續比對兩端字元 | @2 [next] 這一輪比對完了，看 left 和 right 是否已經相遇 @layout sidebar:45 open:callgraph close:container
        if (s[left] != s[right]) {   //@ @guide [比對字元#orange] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字 {s[left]} 和第 {right} 個字 {s[right]} | @2 [next] 兩端字元不相同，直接回傳 false @layout sidebar:45 open:callgraph close:container
            return false;   //@ @guide [回傳 false#red] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 兩端字元不同，這不是回文，回傳 false @layout sidebar:45 open:callgraph close:container
        }
        left++;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 字元相同，left 往右移一格 @layout sidebar:45 open:callgraph close:container
        right--;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] right 往左移一格，繼續往中間靠攏 @layout sidebar:45 open:callgraph close:container
    }
    return true;   //@ @guide [回傳 true#green] left={left} right={right} @tts [next] 左右指標已經相遇，所有字元都配對成功，回傳 true @layout sidebar:45 open:callgraph close:container
}

int main() {
    string s;   //@ @guide [讀取輸入] s={s} @tts [continue] 讀取輸入字串 s @layout sidebar:45 open:callgraph close:container
    while (cin >> s) {   //@ @guide [讀取輸入] s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 繼續讀下一個字串 @layout sidebar:45 open:callgraph close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷結果] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 | @2 [step-in] 再次呼叫 isPalindrome(s)，檢查 s={s} @layout sidebar:50 open:callgraph close:container
        else cout << "No" << endl;   //@ @guide [判斷結果] s={s} @tts [next] 不是回文，輸出 No @layout sidebar:45 open:callgraph close:container
    }
    return 0;   //@ @guide [結束] @tts [continue] 程式結束 @layout sidebar:45 open:callgraph close:container
}