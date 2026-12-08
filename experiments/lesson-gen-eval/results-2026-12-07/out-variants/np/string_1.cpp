#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;  //@ @guide [初始化#blue] left={left} right={right} @tts [next] 進入 isPalindrome，先把左右指標設到字串兩端 @layout sidebar:50 open:callgraph close:locals
    int right = s.length() - 1;  //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 指到字串最後一個字元，索引是 {right} @layout sidebar:50 open:callgraph close:locals
    
    while (left < right) {  //@ @guide [迴圈條件#green] left={left} right={right} @tts [next] 檢查 left < right，目前 left 是 {left}，right 是 {right} | @2 [next] 繼續檢查，left={left} right={right} @layout sidebar:50 open:callgraph close:locals
        if (s[left] != s[right]) {  //@ @guide [比對字元#red] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字元 {s[left]} 與第 {right} 個字元 {s[right]} | @2 [next] 比對第 {left} 個字元 {s[left]} 與第 {right} 個字元 {s[right]} @layout sidebar:50 open:callgraph close:locals
            return false;  //@ @guide [不匹配#red] 回傳 false ← s[{left}] != s[{right}] @tts [next] 兩個字元不相同，這不是回文，回傳 false @layout sidebar:50 open:callgraph close:locals
        }
        left++;  //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 左指標右移，left 變成 {left} @layout sidebar:50 open:callgraph close:locals
        right--;  //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 右指標左移，right 變成 {right} @layout sidebar:50 open:callgraph close:locals
    }
    return true;  //@ @guide [匹配成功#green] 回傳 true ← 左右指標相遇，所有字元都匹配 @tts [next] 左右指標相遇，沒有發現不匹配，回傳 true @layout sidebar:50 open:callgraph close:locals
}

int main() {
    string s;  //@ @guide [讀取輸入] s={s} @tts [continue] 讀取輸入字串 s @layout sidebar:50 open:callgraph close:locals
    while (cin >> s) {  //@ @guide [讀取輸入] s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 讀入下一個字串 s={s} @layout sidebar:50 open:callgraph close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;  //@ @guide [呼叫判斷] s={s} @tts [step-in] 呼叫 isPalindrome({s})，進入判斷 | @2 [step-in] 呼叫 isPalindrome({s})，進入判斷 @layout sidebar:50 open:callgraph close:locals
        else cout << "No" << endl;  //@ @guide [輸出結果] s={s} @tts [next] 不是回文，輸出 No | @2 [next] 不是回文，輸出 No @layout sidebar:50 open:callgraph close:locals
    }
    return 0;  //@ @guide [結束] @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:50 open:callgraph close:locals
}