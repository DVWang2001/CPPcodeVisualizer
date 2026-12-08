#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide 左指標 left={left} @tts [next] 左指標從 0 開始 @layout sidebar:40 open:locals
    int right = s.length() - 1;   //@ @guide 右指標 right={right} @tts [next] 右指標從字串最後一個字開始 @layout sidebar:40 open:locals
    
    while (left < right) {   //@ @guide 左右指標：left={left} right={right} @tts [next] 只要左右指標還沒相遇，就繼續比對 | @2 [next] 這一輪比對完，繼續下一輪
        if (s[left] != s[right]) {   //@ @guide 比對 s[{left}] 與 s[{right}] @tts [next] 比對第 {left} 個字與第 {right} 個字 | @2 [next] 繼續比對下一對
            return false;   //@ @guide 回傳 false ← 找到不相等的字 @tts [next] 找到不相等的字，這不是回文，回傳 false @layout sidebar:50 open:callgraph
        }
        left++;   //@ @guide left 往右移動：left={left} @tts [next] 左指標往右移一格
        right--;   //@ @guide right 往左移動：right={right} @tts [next] 右指標往左移一格
    }
    return true;   //@ @guide 回傳 true ← 沒有找到不相等的字 @tts [next] 左右指標都相遇了，沒有不相等的字，回傳 true @layout sidebar:50 open:callgraph
}

int main() {
    string s;   //@ @guide 宣告字串 s @tts [next] 宣告字串 s，準備讀入輸入 @layout sidebar:40 open:locals
    while (cin >> s) {   //@ @guide 讀入字串 s={s} @tts [next] 讀入一個字串 | @2 [next] 讀入下一個字串 @layout sidebar:40 open:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide 呼叫 isPalindrome({s}) @tts [step-in] 呼叫 isPalindrome({s})，進入函式判斷 @layout sidebar:50 open:callgraph
        else cout << "No" << endl;   //@ @guide 輸出 No @tts [next] 不是回文，輸出 No @layout sidebar:40 open:locals
    }
    return 0;   //@ @guide 程式結束 @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:locals
}