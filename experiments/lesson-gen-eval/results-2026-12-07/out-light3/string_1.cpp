#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {  //@ @guide [檢查回文#blue] {s} @tts [next] 檢查字串 {s} 是否為回文 @layout sidebar:50 open:container close:locals
    int left = 0;              //@ @guide {left} @tts [next] 設定左指標 {left} @layout open:container
    int right = s.length() - 1; //@ @guide {right} @tts [next] 設定右指標 {right} @layout open:container
    
    while (left < right) {     //@ @guide [迴圈#yellow] {left} vs {right} @tts [next] 進入迴圈，左 {left} 右 {right} @layout open:container
        if (s[left] != s[right]) {  //@ @guide [比較#red] {s[left]} vs {s[right]} @tts [next] 比較字元 {s[left]} 與 {s[right]} @layout open:container
            return false;      //@ @guide [結論#red] false @tts [next] 發現不相等，回傳 false @layout close:container
        }
        left++;              //@ @guide {left} @tts [next] 左指標遞增 {left} @layout open:container
        right--;             //@ @guide {right} @tts [next] 右指標遞減 {right} @layout open:container
    }
    return true;             //@ @guide [結論#green] true @tts [next] 完成檢查，回傳 true @layout close:container
}

int main() {               //@ @guide [主程式#blue] @tts [next] 程式開始 @layout sidebar:40 open:callgraph
    string s;              //@ @guide {s} @tts [next] 宣告字串 {s} @layout open:container
    while (cin >> s) {     //@ @tts [continue] @layout open:container
        if (isPalindrome(s)) cout << "Yes" << endl;  //@ @tts [next] 呼叫 isPalindrome @layout open:container
        else cout << "No" << endl;  //@ @tts [next] 輸出結果 @layout open:container
    }
    return 0;            //@ @guide [回傳#green] 0 @tts [continue] 程式正常結束 @layout sidebar:60 open:watch_table
}