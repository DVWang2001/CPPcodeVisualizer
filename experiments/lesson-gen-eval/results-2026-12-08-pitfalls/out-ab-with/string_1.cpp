#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 設定左右指標，left 從 0 開始，right 從字串長度減一開始 @layout sidebar:50 open:callgraph,container close:locals
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 設定為字串最後一個字元的索引 @layout sidebar:50 open:callgraph,container close:locals
    
    while (left < right) {      //@ @guide [迴圈條件#green] left={left} right={right} @tts [next] 只要左右指標沒有相遇，就繼續比對 | @2 [next] 這一輪比對完了，看左右指標是否還沒相遇 @layout sidebar:50 open:callgraph,container close:locals
        if (s[left] != s[right]) {      //@ @guide [字元比對#orange] s[left]={s[left]} s[right]={s[right]} @tts [next] 比對第 {left} 個字元與第 {right} 個字元是否相同 | @2 [next] 繼續比對下一對字元 @layout sidebar:50 open:callgraph,container close:locals
            return false;   //@ @guide [不匹配#red] 回傳 false ← s[left] != s[right] @tts [next] 兩個字元不同，這不是回文，回傳 false @layout sidebar:50 open:callgraph,container close:locals
        }
        left++;     //@ @guide [移動指標#green] left={left} right={right} @tts [next] 左指標右移，右指標左移，繼續往中間靠攏 | @2 [next] 指標再往中間移動 @layout sidebar:50 open:callgraph,container close:locals
        right--;    //@ @guide [移動指標#green] left={left} right={right} @tts [next] 左指標右移，右指標左移，繼續往中間靠攏 | @2 [next] 指標再往中間移動 @layout sidebar:50 open:callgraph,container close:locals
    }
    return true;    //@ @guide [匹配成功#green] 回傳 true ← 左右指標已相遇，所有字元都匹配 @tts [next] 左右指標已經相遇，沒有發現不匹配的字元，這是回文，回傳 true @layout sidebar:50 open:callgraph,container close:locals
}

int main() {
    string s;       //@ @guide [讀取輸入#blue] s={s} @tts [continue] 讀取輸入字串 @layout sidebar:40 open:callgraph,container close:locals
    while (cin >> s) {      //@ @guide [讀取輸入#blue] s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 繼續讀入下一個字串 s={s} @layout sidebar:40 open:callgraph,container close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷結果#blue] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 | @2 [step-in] 再次呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 @layout sidebar:50 open:callgraph,container close:locals
        else cout << "No" << endl;    //@ @guide [判斷結果#blue] s={s} @tts [next] s={s} 不是回文，輸出 No @layout sidebar:50 open:callgraph,container close:locals
    }
    return 0;   //@ @guide [結束#green] 程式結束 @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:callgraph,container close:locals
}