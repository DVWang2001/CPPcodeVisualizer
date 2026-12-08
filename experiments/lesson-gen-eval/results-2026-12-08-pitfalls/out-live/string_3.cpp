#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [回文判斷#blue] left={left} right={right} @tts [next] 進入 isPalindrome，先把左右指標設到字串兩端 @layout sidebar:50 open:callgraph close:locals
    int right = s.length() - 1;   //@ @guide [回文判斷#blue] left={left} right={right} @tts [next] right 指到字串最後一個字元，索引是 {right}
    
    while (left < right) {      //@ @guide [回文判斷#blue] left={left} right={right} @tts [next] 只要左右還沒相遇，就繼續比對 | @2 [next] 這一輪比對完了，看左右是否還沒相遇
        if (s[left] != s[right]) {  //@ @guide [回文判斷#blue] left={left} right={right} s[left]={s[left]} s[right]={s[right]} @tts [next] 比對第 {left} 個字元 {s[left]} 與第 {right} 個字元 {s[right]} | @2 [next] 這一輪比對完，繼續往中間縮
            return false;   //@ @guide [回文判斷#blue] 回傳 false ← s[left] != s[right] @tts [next] 找到不一樣的字元，這不是回文，回傳 false @layout sidebar:50 open:callgraph
        }
        left++;             //@ @guide [回文判斷#blue] left={left} right={right} @tts [next] 左指標向右移動一格 @layout sidebar:50 open:callgraph
        right--;            //@ @guide [回文判斷#blue] left={left} right={right} @tts [next] 右指標向左移動一格 @layout sidebar:50 open:callgraph
    }
    return true;            //@ @guide [回文判斷#blue] 回傳 true ← 左右指標相遇，所有字元都配對成功 @tts [next] 左右指標相遇，沒有找到不一樣的字元，回傳 true @layout sidebar:50 open:callgraph
}

int main() {
    string s;               //@ @guide [主程式#green] s={s} @tts [next] 進入 main，準備讀入字串 @layout sidebar:40 open:callgraph
    while (cin >> s) {      //@ @guide [主程式#green] s={s} @tts [next] 讀入一個字串，s={s} | @2 [next] 再讀下一個字串，s={s}
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [主程式#green] s={s} @tts [step-in] 呼叫 isPalindrome({s})，看看是不是回文 | @2 [step-in] 再次呼叫 isPalindrome({s}) @layout sidebar:50 open:callgraph
        else cout << "No" << endl;    //@ @guide [主程式#green] s={s} @tts [next] 不是回文，輸出 No @layout sidebar:40 open:callgraph
    }
    return 0;               //@ @guide [主程式#green] 程式結束 @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:callgraph
}