#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化] left={left} right={right} @tts [next] 宣告左右指標，left 從 0 開始，right 從最後一個字元開始 @layout sidebar:45 open:container
    int right = s.length() - 1;   //@ @guide [初始化] left={left} right={right} @tts [next] right 設為字串長度減 1，也就是最後一個字元的索引 @layout sidebar:45 open:container
    
    while (left < right) {      //@ @guide [迴圈條件] left={left} right={right} s={s} @tts [next] 只要左右指標沒有相遇，就繼續比對 | @2 [next] 這一輪比對完了，檢查還有沒有下一輪 @layout sidebar:50 open:container
        if (s[left] != s[right]) {      //@ @guide [比對] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字元與第 {right} 個字元是否相同 | @2 [next] 這一輪比對完了，繼續往中間縮 @layout sidebar:50 open:container pop:s:left pop:s:right
            return false;   //@ @guide [不匹配] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 兩個字元不同，這不是回文，回傳 false @layout sidebar:50 open:container
        }
        left++;     //@ @guide [縮小範圍] left={left} right={right} @tts [next] 左指標向右移動一格 @layout sidebar:45 open:container
        right--;    //@ @guide [縮小範圍] left={left} right={right} @tts [next] 右指標向左移動一格 @layout sidebar:45 open:container
    }
    return true;    //@ @guide [結束] 左右指標已相遇，所有字元都匹配 @tts [next] 左右指標已經相遇，沒有發現不同的字元，這是回文，回傳 true @layout sidebar:45 open:container
}

int main() {
    string s;       //@ @guide [讀取] s={s} @tts [continue] 讀入一個字串 @layout sidebar:40 open:container
    while (cin >> s) {      //@ @guide [迴圈條件] s={s} @tts [next] 讀入字串 s={s} | @2 [next] 這一輪處理完了，繼續讀下一個字串 @layout sidebar:45 open:container
        if (isPalindrome(s)) cout << "Yes" << endl;     //@ @guide [判斷] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 | @2 [next] 回到 main，根據結果輸出 Yes 或 No @layout sidebar:50 open:callgraph,container
        else cout << "No" << endl;      //@ @guide [輸出] s={s} @tts [next] s={s} 不是回文，輸出 No @layout sidebar:45 open:container
    }
    return 0;       //@ @guide [結束] 所有輸入處理完畢 @tts [continue] 程式結束 @layout sidebar:40 open:container
}