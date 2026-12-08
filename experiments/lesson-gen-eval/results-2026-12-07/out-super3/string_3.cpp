#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 進入 isPalindrome，先把左右指標設到字串兩端 @layout sidebar:45 open:callgraph close:container
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 指到字串最後一個字元，索引是 {right} @layout sidebar:45 open:callgraph close:container
    
    while (left < right) {   //@ @guide [迴圈條件#green] left={left} right={right} @tts [next] 只要左右指標沒有交錯，就繼續比對 | @2 [next] 這一輪比對完了，檢查還有沒有下一輪 @layout sidebar:45 open:callgraph close:container
        if (s[left] != s[right]) {   //@ @guide [比對#orange] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字元和第 {right} 個字元，看是不是一樣 | @2 [next] 兩邊都比對過了，回到迴圈條件判斷 @layout sidebar:45 open:callgraph close:container
            return false;   //@ @guide [不對稱#red] 回傳 false ← s[{left}] != s[{right}] @tts [next] 兩邊字元不同，這不是迴文，回傳 false @layout sidebar:45 open:callgraph close:container
        }
        left++;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 左指標往右移一格 @layout sidebar:45 open:callgraph close:container
        right--;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 右指標往左移一格 @layout sidebar:45 open:callgraph close:container
    }
    return true;   //@ @guide [回傳#green] 回傳 true ← 左右指標交錯，所有字元都配對成功 @tts [next] 左右指標已經交錯，沒有找到不一樣的字元，回傳 true @layout sidebar:45 open:callgraph close:container
}

int main() {
    string s;   //@ @guide [讀取#blue] s={s} @tts [next] 讀入一個字串 s @layout sidebar:45 open:callgraph close:container
    while (cin >> s) {   //@ @guide [讀取#blue] s={s} @tts [next] 讀入下一個字串，s={s} | @2 [next] 繼續讀下一個字串 @layout sidebar:45 open:callgraph close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷#blue] s={s} @tts [step-in] 呼叫 isPalindrome({s})，看看是不是迴文 | @2 [next] 回到 main，根據結果輸出 Yes 或 No @layout sidebar:45 open:callgraph close:container
        else cout << "No" << endl;   //@ @guide [判斷#blue] s={s} @tts [next] 不是迴文，輸出 No @layout sidebar:45 open:callgraph close:container
    }
    return 0;   //@ @guide [結束#green] 程式結束 @tts [continue] 所有輸入都處理完了，程式結束 @layout sidebar:45 open:callgraph close:container
}