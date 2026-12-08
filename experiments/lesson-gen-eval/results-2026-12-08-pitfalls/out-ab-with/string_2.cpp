#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 進入 isPalindrome，先把左右指標設為字串兩端 @layout sidebar:50 open:callgraph close:container
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 指到字串最後一個字元 @layout sidebar:50 open:callgraph close:container
    
    while (left < right) {   //@ @guide [迴圈條件#yellow] left={left} right={right} @tts [next] 只要左右指標沒有交錯就繼續比對 | @2 [next] 這一輪比對完了，檢查還有沒有下一輪 @layout sidebar:50 open:callgraph close:container
        if (s[left] != s[right]) {   //@ @guide [比對#red] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字元與第 {right} 個字元 | @2 [next] 這一輪比對完了，繼續往中間縮 @layout sidebar:50 open:callgraph close:container
            return false;   //@ @guide [結果#red] 回傳 false ← s[{left}] != s[{right}] @tts [next] 找到不相同的字元，這不是回文，回傳 false @layout sidebar:50 open:callgraph close:container
        }
        left++;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 左指標右移 @layout sidebar:50 open:callgraph close:container
        right--;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 右指標左移 @layout sidebar:50 open:callgraph close:container
    }
    return true;   //@ @guide [結果#green] 回傳 true ← 左右指標已交錯，沒有找到不相同的字元 @tts [next] 左右指標已經交錯，沒有不相同的字元，這是回文，回傳 true @layout sidebar:50 open:callgraph close:container
}

int main() {
    string s;   //@ @guide [讀取#blue] s={s} @tts [continue] 讀取輸入字串 @layout sidebar:50 open:callgraph close:container
    while (cin >> s) {   //@ @guide [讀取#blue] s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 繼續讀下一個字串 @layout sidebar:50 open:callgraph close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷#blue] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 | @2 [next] 回到 main，根據結果輸出 Yes 或 No @layout sidebar:50 open:callgraph close:container
        else cout << "No" << endl;   //@ @guide [判斷#blue] s={s} @tts [next] 不是回文，輸出 No @layout sidebar:50 open:callgraph close:container
    }
    return 0;   //@ @guide [結束#blue] @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:50 open:callgraph close:container
}