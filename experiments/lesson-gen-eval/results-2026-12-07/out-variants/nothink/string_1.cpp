#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [函式入口#blue] 左指標 left={left}，右指標 right={right} @tts [step-in] 進入 isPalindrome，左指標從 0 開始，右指標從字串最後一個字開始 | @2 [step-in] 再次進入，left={left}，right={right} @layout sidebar:50 open:callgraph close:container
    int right = s.length() - 1;   //@ @guide left={left} right={right} @tts [next] 右指標設為字串長度減一，也就是最後一個字的索引 @layout sidebar:50 open:callgraph close:container
    
    while (left < right) {   //@ @guide left={left} right={right} @tts [next] 只要左指標還小於右指標，就繼續比對 | @2 [next] 這一圈結束，檢查還有沒有下一圈 @layout sidebar:50 open:callgraph close:container
        if (s[left] != s[right]) {   //@ @guide s[left]={s[left]} s[right]={s[right]} @tts [next] 比對左右兩端的字：s[{left}] 跟 s[{right}] | @2 [next] 比對下一對字元 @layout sidebar:50 open:callgraph close:container
            return false;   //@ @guide 回傳 false ← s[{left}] != s[{right}] @tts [next] 兩個字不一樣，不是迴文，回傳 false @layout sidebar:50 open:callgraph close:container
        }
        left++;   //@ @guide left={left} @tts [next] 左指標向右移動一格 @layout sidebar:50 open:callgraph close:container
        right--;   //@ @guide right={right} @tts [next] 右指標向左移動一格 @layout sidebar:50 open:callgraph close:container
    }
    return true;   //@ @guide 回傳 true ← 左右指標相遇，所有字都配對成功 @tts [next] 左右指標相遇，沒有找到不一樣的字，回傳 true @layout sidebar:50 open:callgraph close:container
}

int main() {
    string s;   //@ @guide [主程式#green] @tts [next] 主程式開始，準備讀入字串 @layout sidebar:40 open:callgraph
    while (cin >> s) {   //@ @guide s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 讀入下一個字串 s={s} @layout sidebar:40 open:callgraph
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 呼叫 isPalindrome({s})，看看是不是迴文 | @2 [step-in] 再次呼叫 isPalindrome({s}) @layout sidebar:50 open:callgraph close:container
        else cout << "No" << endl;   //@ @guide s={s} @tts [next] 不是迴文，輸出 No @layout sidebar:50 open:callgraph close:container
    }
    return 0;   //@ @guide @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:callgraph
}