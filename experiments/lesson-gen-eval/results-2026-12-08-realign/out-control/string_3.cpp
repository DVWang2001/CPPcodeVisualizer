#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 宣告左右指標，left 從 0 開始，right 從字串最後一個字元開始 @layout sidebar:50 open:container close:locals
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 設為字串長度減 1，也就是最後一個字元的索引 @layout sidebar:50 open:container close:locals
    
    while (left < right) {   //@ @guide [迴圈條件#orange] left={left} right={right} @tts [next] 只要左右指標還沒相遇，就繼續比對 | @2 [next] 左右指標已經相遇或交錯，迴圈結束 @layout sidebar:50 open:container close:locals
        if (s[left] != s[right]) {   //@ @guide [比對字元#red] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字元和第 {right} 個字元是否相同 | @2 [next] 兩個字元不同，這不是回文，直接回傳 false @layout sidebar:50 open:container close:locals
            return false;   //@ @guide [回傳#red] result ← false @tts [next] 字元不相同，回傳 false，這不是回文字串 @layout sidebar:50 open:container close:locals
        }
        left++;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 左指標向右移動一格 @layout sidebar:50 open:container close:locals
        right--;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 右指標向左移動一格，繼續往中間靠攏 @layout sidebar:50 open:container close:locals
    }
    return true;   //@ @guide [回傳#green] result ← true @tts [next] 左右指標都沒發現不同的字元，回傳 true，這是回文字串 @layout sidebar:50 open:container close:locals
}

int main() {
    string s;   //@ @guide [讀取輸入] s={s} @tts [continue] 讀取一個字串 @layout sidebar:50 open:container close:locals
    while (cin >> s) {   //@ @guide [讀取輸入] s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 繼續讀下一個字串 @layout sidebar:50 open:container close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷結果] s={s} @tts [step-in] 判斷 s 是否為回文字串 | @2 [next] 判斷完成，輸出結果 @layout sidebar:50 open:callgraph close:locals
        else cout << "No" << endl;   //@ @guide [判斷結果] s={s} @tts [next] s 不是回文字串，輸出 No @layout sidebar:50 open:callgraph close:locals
    }
    return 0;   //@ @guide [結束] @tts [continue] 程式結束 @layout sidebar:50 open:callgraph close:locals
}