#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [初始化#blue] n={n} @tts [next] 先把陣列長度存進 n，這次是 {n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide [外層迴圈#blue] i={i} @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide [內層迴圈#blue] j={j} @tts [next] 開始比第 {j} 個與第 {j+1} 個 | @2 [next] 這一格比完了，看還有沒有下一格 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide [比較#orange] {arr[j]} 與 {arr[j+1]} @tts [next] 比較 {arr[j]} 與 {arr[j+1]}，前面比後面大嗎？ @layout sidebar:50 open:container pop:arr
                swap(arr[j], arr[j + 1]);   //@ @guide [交換#red] {arr[j]} 與 {arr[j+1]} @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換兩者 @layout sidebar:50 open:container pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide [初始陣列#blue] {arr} @tts [next] 陣列初始化為 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);   //@ @guide [呼叫排序#blue] {arr} @tts [step-in] 呼叫 bubbleSort，讓我們進入看看 @layout sidebar:50 open:container,callgraph
    cout << "排序後：";   //@ @guide [輸出#green] {arr} @tts [next] 排序結束，輸出結果 @layout sidebar:40 open:container
    for (int x : arr) cout << x << " ";   //@ @guide [輸出#green] {arr} @tts [next] 把每個元素印出來 @layout sidebar:40 open:container
    cout << endl;   //@ @guide [輸出#green] {arr} @tts [next] 換行 @layout sidebar:40 open:container
    return 0;   //@ @guide [結束#green] @tts [continue] 程式結束 @layout sidebar:40 open:container
}