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
    int n = arr.size();  //@ @guide 目前陣列大小 {n} @tts [next] 開始排序，陣列大小是 {n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {  //@ @guide 目前進行第 {i} 輪 @tts [next] 開始第 {i} 輪 @layout sidebar:55 open:container
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide 目前比較到第 {j} 格 @tts [next] 現在比較第 {j} 格和第 {j + 1} 格 @layout sidebar:60 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide 發現逆順：arr[{j}]={arr[j]} > arr[{j + 1}]={arr[j + 1]} @tts [next] 發現逆順，需要交換 @layout pop:arr:orange
                swap(arr[j], arr[j + 1]);  //@ @guide 交換 arr[{j}] 與 arr[{j + 1}] @tts [next] 交換完成 @layout pull:arr:orange,lightblue->lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide 初始陣列：{arr} @tts [next] 初始陣列是 {arr} @layout sidebar:55 open:container
    bubbleSort(arr);  //@ @guide [呼叫#blue] 進入 bubbleSort @tts [step-in] 進入排序函式 @layout sidebar:50 open:container,callgraph close:locals
    cout << "排序後：";  //@ @guide 即將輸出排序後結果 @tts [next] 輸出排序後結果 @layout sidebar:40 open:visualizer
    for (int x : arr) cout << x << " ";  //@ @guide 輸出陣列元素 @tts [next] 輸出每個元素 @layout
    cout << endl;  //@ @guide 結束輸出 @tts [continue] 結束程式 @layout sidebar:60 open:watch_table
    return 0;  //@ @guide 回傳 0 @tts [continue] 程式結束 @layout sidebar:0
}