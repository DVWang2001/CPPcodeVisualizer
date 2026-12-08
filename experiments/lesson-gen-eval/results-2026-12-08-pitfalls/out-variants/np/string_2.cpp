#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 先把兩個指標設好，left 從開頭，right 從結尾 @layout sidebar:50 open:callgraph,container close:locals
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 設為字串長度減一，也就是最後一個字的索引 @layout sidebar:50 open:callgraph,container close:locals
    
    while (left < right) {   //@ @guide [迴圈條件#green] left={left} right={right} @tts [next] 只要 left 還小於 right，就繼續往中間比 | @2 [next] 這一輪比完，繼續看還有沒有下一輪 @layout sidebar:50 open:callgraph,container close:locals
        if (s[left] != s[right]) {   //@ @guide [比對#orange] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比較第 {left} 個字跟第 {right} 個字，看是不是一樣 | @2 [next] 繼續比對下一對 @layout sidebar:50 open:callgraph,container close:locals
            return false;   //@ @guide [不匹配#red] 回傳 false ← s[{left}] != s[{right}] @tts [next] 兩個字不一樣，這不是回文，直接回傳 false @layout sidebar:50 open:callgraph close:container
        }
        left++;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 左指標往右移一格 @layout sidebar:50 open:callgraph,container close:locals
        right--;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 右指標往左移一格，繼續往中間靠 @layout sidebar:50 open:callgraph,container close:locals
    }
    return true;   //@ @guide [匹配成功#green] 回傳 true ← 左右指標已經相遇，沒有找到不匹配的字 @tts [next] 左右指標已經相遇，沒有任何一對字不一樣，這是回文，回傳 true @layout sidebar:50 open:callgraph close:container
}

int main() {
    string s;   //@ @guide [讀取輸入#blue] s={s} @tts [continue] 讀進一個字串 @layout sidebar:40 open:container close:locals
    while (cin >> s) {   //@ @guide [迴圈條件#green] s={s} @tts [next] 讀進字串 s={s}，準備判斷是不是回文 | @2 [next] 繼續讀下一個字串 @layout sidebar:40 open:container close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷結果#blue] s={s} @tts [step-in] 呼叫 isPalindrome(s)，進去看看判斷過程 | @2 [next] 回到 main，根據結果輸出 Yes 或 No @layout sidebar:50 open:callgraph,container close:locals
        else cout << "No" << endl;   //@ @guide [判斷結果#blue] s={s} @tts [next] 不是回文，輸出 No @layout sidebar:50 open:callgraph,container close:locals
    }
    return 0;   //@ @guide [結束#green] 程式結束 @tts [continue] 所有輸入都處理完了，程式結束 @layout sidebar:40 open:callgraph close:container
}