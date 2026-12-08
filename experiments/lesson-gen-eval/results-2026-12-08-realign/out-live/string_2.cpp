#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [回文判斷#blue] left={left} right={right} @tts [next] 進入 isPalindrome，先把左右指標設到兩端 @layout sidebar:50 open:callgraph,container close:locals
    int right = s.length() - 1;   //@ @guide left={left} right={right} @tts [next] right 指到字串最後一個字元，索引是 {right}
    
    while (left < right) {   //@ @guide left={left} right={right} @tts [next] 只要左右指標沒有相遇，就繼續比對 | @2 [next] 這一輪比對完了，看左右指標有沒有相遇
        if (s[left] != s[right]) {   //@ @guide s[left]={s[left]} s[right]={s[right]} @tts [next] 比對第 {left} 個字元跟第 {right} 個字元，看是不是一樣 | @2 [next] 這一輪比對完了，繼續往中間縮
            return false;   //@ @guide [不匹配#red] 回傳 false ← s[{left}] != s[{right}] @tts [next] 兩個字元不一樣，這不是回文，直接回傳 false @layout sidebar:40 open:callgraph
        }
        left++;   //@ @guide left={left} right={right} @tts [next] 左指標往右移一格 @layout sidebar:40 open:callgraph
        right--;   //@ @guide left={left} right={right} @tts [next] 右指標往左移一格 @layout sidebar:40 open:callgraph
    }
    return true;   //@ @guide [匹配#green] 回傳 true ← 左右指標已相遇，所有字元都匹配 @tts [next] 左右指標已經相遇，沒有找到不匹配的字元，這是回文，回傳 true @layout sidebar:40 open:callgraph
}

int main() {
    string s;   //@ @guide s={s} @tts [next] 準備讀入字串 @layout sidebar:40 open:callgraph
    while (cin >> s) {   //@ @guide s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 又讀進一個字串 s={s}，繼續判斷
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 呼叫 isPalindrome({s})，看看是不是回文 | @2 [step-in] 又判斷一個字串 s={s} @layout sidebar:50 open:callgraph
        else cout << "No" << endl;   //@ @guide s={s} @tts [next] 不是回文，輸出 No @layout sidebar:40 open:callgraph
    }
    return 0;   //@ @guide [結束#green] 所有輸入處理完畢 @tts [continue] 沒有更多輸入了，程式結束 @layout sidebar:40 open:callgraph
}