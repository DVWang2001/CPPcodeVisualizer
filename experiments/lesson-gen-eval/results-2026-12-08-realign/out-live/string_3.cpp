#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 先把兩個指標設好，left 從開頭，right 從結尾 @layout sidebar:50 open:container
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 設為字串長度減一，也就是最後一個字元的位置 @layout sidebar:50 open:container
    
    while (left < right) {      //@ @guide [迴圈條件#yellow] left={left} right={right} @tts [next] 只要 left 還沒跟 right 相遇，就繼續比對 | @2 [next] left={left} right={right}，這一輪還沒結束，繼續比對 @layout sidebar:50 open:container
        if (s[left] != s[right]) {  //@ @guide [比對#red] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字元跟第 {right} 個字元，看是不是一樣 | @2 [next] 第 {left} 個字元跟第 {right} 個字元，繼續比對 @layout sidebar:50 open:container
            return false;   //@ @guide [不匹配#red] 回傳 false ← s[{left}] != s[{right}] @tts [next] 兩個字元不一樣，這不是回文，直接回傳 false @layout sidebar:50 open:container
        }
        left++;     //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 左指標往右移一格 @layout sidebar:50 open:container
        right--;    //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 右指標往左移一格，繼續往中間靠 @layout sidebar:50 open:container
    }
    return true;    //@ @guide [匹配#green] 回傳 true ← 左右指標已相遇，所有字元都匹配 @tts [next] 左右指標已經相遇，沒有發現不匹配的字元，這是回文，回傳 true @layout sidebar:50 open:container
}

int main() {
    string s;       //@ @guide [讀取輸入] s={s} @tts [next] 讀入一個字串 s @layout sidebar:40 open:container
    while (cin >> s) {  //@ @guide [讀取輸入] s={s} @tts [next] 讀入下一個字串 s={s} | @2 [next] 繼續讀入下一個字串 s={s} @layout sidebar:40 open:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷結果] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s={s} 是不是回文 | @2 [next] 回到 main，s={s} 的判斷已經完成 @layout sidebar:50 open:callgraph,container
        else cout << "No" << endl;    //@ @guide [判斷結果] s={s} @tts [next] 不是回文，輸出 No @layout sidebar:50 open:container
    }
    return 0;   //@ @guide [結束] @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:container
}