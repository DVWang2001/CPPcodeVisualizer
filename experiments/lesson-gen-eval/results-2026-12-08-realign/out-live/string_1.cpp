#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 宣告左右指標，left 從 0 開始，right 從字串最後一個字開始 @layout sidebar:45 open:callgraph close:container
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 設為字串長度減 1，也就是最後一個字的索引 @layout sidebar:45 open:callgraph close:container
    
    while (left < right) {   //@ @guide [迴圈條件#green] left={left} right={right} @tts [next] 檢查 left 是否小於 right，還沒碰面就繼續比對 | @2 [next] left 已經碰到或超過 right，迴圈結束 @layout sidebar:45 open:callgraph close:container
        if (s[left] != s[right]) {   //@ @guide [比對#orange] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比較第 {left} 個字 {s[left]} 與第 {right} 個字 {s[right]}，兩者是否相同 | @2 [next] 兩字相同，繼續往中間縮 @layout sidebar:50 open:callgraph close:container
            return false;   //@ @guide [回傳#red] false @tts [next] 找到不同的字，這不是回文，回傳 false @layout sidebar:45 open:callgraph close:container
        }
        left++;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 左指標向右移動一格 @layout sidebar:45 open:callgraph close:container
        right--;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 右指標向左移動一格 @layout sidebar:45 open:callgraph close:container
    }
    return true;   //@ @guide [回傳#green] true @tts [next] 左右指標碰面都沒找到不同，這是回文，回傳 true @layout sidebar:45 open:callgraph close:container
}

int main() {
    string s;   //@ @guide [讀取#blue] s={s} @tts [continue] 讀入一個字串 @layout sidebar:40 open:callgraph close:container
    while (cin >> s) {   //@ @guide [讀取#blue] s={s} @tts [next] 讀入字串 s={s}，準備判斷是否為回文 | @2 [next] 讀入下一個字串 s={s} @layout sidebar:40 open:callgraph close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷#blue] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 | @2 [step-in] 再次呼叫 isPalindrome(s)，檢查 s={s} @layout sidebar:50 open:callgraph close:container
        else cout << "No" << endl;   //@ @guide [輸出#blue] s={s} @tts [next] 不是回文，輸出 No | @2 [next] 不是回文，輸出 No @layout sidebar:40 open:callgraph close:container
    }
    return 0;   //@ @guide [結束#green] @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:callgraph close:container
}