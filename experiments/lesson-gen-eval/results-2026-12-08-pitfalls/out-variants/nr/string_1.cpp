#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 宣告左右指標，left 從 0 開始，right 從字串最後一個字開始 @layout sidebar:45 open:callgraph,container close:locals
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 設為字串長度減 1，也就是最後一個字的索引 @layout sidebar:45 open:callgraph,container close:locals
    
    while (left < right) {   //@ @guide [迴圈條件#green] left={left} right={right} s={s} @tts [next] 只要 left 小於 right，就繼續比對兩端字元 | @2 [next] 這一輪比對完了，看 left 是否還小於 right @layout sidebar:45 open:callgraph,container close:locals
        if (s[left] != s[right]) {   //@ @guide [比對#orange] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字 {s[left]} 與第 {right} 個字 {s[right]} | @2 [next] 比對兩端字元，看是否相同 @layout sidebar:45 open:callgraph,container close:locals
            return false;   //@ @guide [不對稱#red] 回傳 false ← s[{left}] != s[{right}] @tts [next] 兩端字元不同，不是回文，回傳 false @layout sidebar:45 open:callgraph close:container
        }
        left++;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] left 往右移一格 @layout sidebar:45 open:callgraph,container close:locals
        right--;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] right 往左移一格 @layout sidebar:45 open:callgraph,container close:locals
    }
    return true;   //@ @guide [全部比對完#green] 回傳 true ← 左右指標相遇，沒有發現不對稱 @tts [next] 左右指標相遇，所有字元都對稱，回傳 true @layout sidebar:45 open:callgraph close:container
}

int main() {
    string s;   //@ @guide [讀取輸入] s={s} @tts [continue] 讀入一個字串 s @layout sidebar:40 open:callgraph,container close:locals
    while (cin >> s) {   //@ @guide [迴圈條件] s={s} @tts [next] 讀入字串 s={s}，進入迴圈判斷 | @2 [next] 讀入下一個字串 s={s}，繼續判斷 @layout sidebar:40 open:callgraph,container close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷結果] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s 是否為回文 | @2 [step-in] 再次呼叫 isPalindrome(s)，檢查 s={s} @layout sidebar:50 open:callgraph,container close:locals
        else cout << "No" << endl;   //@ @guide [判斷結果] s={s} @tts [next] s 不是回文，輸出 No @layout sidebar:40 open:callgraph,container close:locals
    }
    return 0;   //@ @guide [結束] @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:callgraph close:container
}