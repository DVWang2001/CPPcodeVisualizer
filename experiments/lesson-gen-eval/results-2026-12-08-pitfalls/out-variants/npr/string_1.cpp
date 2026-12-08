#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 先把兩個指標設好，left 從開頭，right 從結尾 @layout sidebar:50 open:callgraph,container close:locals
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 指到字串最後一個字元，索引是 {right}
    
    while (left < right) {   //@ @guide [迴圈條件#green] left={left} right={right} s={s} @tts [next] 只要 left 還沒跟 right 相遇，就繼續比對 | @2 [next] 這一輪比完了，看看 left 和 right 還有沒有交錯
        if (s[left] != s[right]) {   //@ @guide [比對#orange] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字 {s[left]} 和第 {right} 個字 {s[right]}，看看是不是一樣 | @2 [next] 兩邊的字不一樣，直接回傳 false
            return false;   //@ @guide [不匹配#red] 回傳 false ← s[{left}] != s[{right}] @tts [next] 找到不一樣的字，這不是回文，回傳 false @layout sidebar:40 open:callgraph
        }
        left++;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 兩邊的字一樣，left 往右移一格，right 往左移一格，繼續往中間縮 @layout sidebar:50 open:container
        right--;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] right 往左移一格，繼續比對下一對
    }
    return true;   //@ @guide [匹配#green] 回傳 true ← 左右指標相遇，所有字都配對成功 @tts [next] 左右指標已經相遇，沒有找到不一樣的字，這是回文，回傳 true @layout sidebar:40 open:callgraph
}

int main() {
    string s;   //@ @guide [讀取輸入] s={s} @tts [continue] 讀進一個字串 s @layout sidebar:40 open:container close:callgraph
    while (cin >> s) {   //@ @guide [讀取輸入] s={s} @tts [next] 讀進字串 s={s} | @2 [next] 繼續讀下一個字串 @layout sidebar:40 open:container close:callgraph
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [呼叫判斷] s={s} @tts [step-in] 呼叫 isPalindrome(s)，判斷 s={s} 是不是回文 @layout sidebar:50 open:callgraph,container
        else cout << "No" << endl;   //@ @guide [輸出結果] s={s} @tts [next] 不是回文，輸出 No @layout sidebar:40 open:container close:callgraph
    }
    return 0;   //@ @guide [結束] @tts [continue] 所有輸入都處理完了，程式結束 @layout sidebar:40 open:callgraph
}