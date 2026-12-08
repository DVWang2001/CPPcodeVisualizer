// 教案：泡沫排序（Bubble Sort）—— 相鄰兩個比一比，比錯順序就交換
//
// 核心動作只有一個：從左走到右，每次看相鄰兩格，前面比後面大就交換。
// 走完一輪，最大的數字一定會被「推」到最右邊；走 n 輪整個陣列就排好了。
// 陣列故意用 3 個數字，走一輪半就能看完一次交換、一次不交換、排序完成。
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();  //@ @tts [next] 取得陣列長度 {n} @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {  //@ @tts [next] 開始第 {i} 輪排序 @layout sidebar:55 open:container close:locals
        for (int j = 0; j < n - i - 1; j++) {  //@ @tts [next] 目前處理到第 {j} 格，比較 {arr[j]} 與 {arr[j+1]} @layout sidebar:55 open:container close:locals
            if (arr[j] > arr[j + 1]) {  //@ @tts [next] 比較相鄰兩格 {arr[j]} 與 {arr[j+1]}，如果前面大就交換 @layout sidebar:55 open:container close:locals
                swap(arr[j], arr[j + 1]);  //@ @tts [next] 交換 {arr[j]} 與 {arr[j+1]} @layout sidebar:55 open:container close:locals
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide {arr} @tts [next] 開始排序，陣列 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);              //@ @guide [遞迴呼叫#blue] {arr} @tts [step-in] 進入 bubbleSort 函式，陣列 {arr} @layout sidebar:50 open:callgraph,container close:locals
    cout << "排序後：";           //@ @tts [next] 排序完成，準備顯示結果 @layout sidebar:50 open:visualizer close:container
    for (int x : arr) cout << x << " ";  //@ @tts [next] 印出每個元素 {x} @layout sidebar:50 open:visualizer close:container
    cout << endl;                 //@ @tts [continue] 程式結束 @layout sidebar:0 close:container,callgraph,visualizer
    return 0;                     //@ @tts [continue] 回傳 0 結束 @layout sidebar:0 close:container,callgraph,visualizer
}