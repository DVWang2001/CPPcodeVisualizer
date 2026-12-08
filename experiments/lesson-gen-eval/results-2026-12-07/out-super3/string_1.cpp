#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 設定左右指標，left 從 0 開始，right 從字串最後一個字元開始 @layout sidebar:45 open:callgraph close:container
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 設為字串長度減一，也就是最後一個字元的索引 @layout sidebar:45 open:callgraph close:container
    
    while (left < right) {   //@ @guide [迴圈條件#green] left={left} right={right} s={s} @tts [next] 只要 left 小於 right，就繼續比對兩端字元 | @2 [next] left 已經不小於 right，迴圈結束 @layout sidebar:45 open:callgraph close:container
        if (s[left] != s[right]) {   //@ @guide [比對#orange] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字元與第 {right} 個字元是否相同 | @2 [next] 已經比對過所有字元，沒有發現不同 @layout sidebar:45 open:callgraph close:container
            return false;   //@ @guide [結果#red] 回傳 false ← s[{left}]={s[left]} 與 s[{right}]={s[right]} 不同 @tts [next] 兩端字元不同，這不是回文，回傳 false @layout sidebar:45 open:callgraph close:container
        }
        left++;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 左指標右移，右指標左移，縮小比對範圍 @layout sidebar:45 open:callgraph close:container
        right--;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 右指標左移，繼續往中間靠攏 @layout sidebar:45 open:callgraph close:container
    }
    return true;   //@ @guide [結果#green] 回傳 true ← 所有對稱字元都相同 @tts [next] 左右指標相遇，所有字元都配對成功，這是回文，回傳 true @layout sidebar:45 open:callgraph close:container
}

int main() {
    string s;   //@ @guide [讀取#blue] s={s} @tts [continue] 讀取一個字串 @layout sidebar:45 open:callgraph close:container
    while (cin >> s) {   //@ @guide [讀取#blue] s={s} @tts [next] 讀入字串 s={s} | @2 [next] 沒有更多輸入，迴圈結束 @layout sidebar:45 open:callgraph close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷#blue] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 | @2 [next] 回到 main，根據結果輸出 Yes 或 No @layout sidebar:45 open:callgraph close:container
        else cout << "No" << endl;   //@ @guide [輸出#blue] s={s} @tts [next] 不是回文，輸出 No @layout sidebar:45 open:callgraph close:container
    }
    return 0;   //@ @guide [結束#green] 程式結束 @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:45 open:callgraph close:container
}