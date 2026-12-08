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
    int n = arr.size();  //@ @guide 陣列大小 {n} @tts [next] 開始排序，陣列大小是 {n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {  //@ @guide 目前進行第 {i} 輪 @tts [next] 開始第 {i} 輪排序 @layout open:container
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide 目前比對索引 {j} 與 {j+1} @tts [next] 比對索引 {j} 與 {j+1} @layout open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide 目前比對 {arr[j]} 與 {arr[j+1]} @tts [next] 如果 {arr[j]} 大於 {arr[j+1]} 就交換 @layout open:container
                swap(arr[j], arr[j + 1]);  //@ @guide 交換 {arr[j]} 與 {arr[j+1]} @tts [next] 交換 {arr[j]} 與 {arr[j+1]} @layout pop:arr:orange
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide 初始陣列 {arr} @tts [next] 初始陣列是 {arr} @layout open:container close:locals
    bubbleSort(arr);  //@ @guide 呼叫 bubbleSort @tts [step-in] 步入 bubbleSort @layout open:callgraph,container close:locals
    cout << "排序後：";  //@ @guide 輸出前狀態 @tts [next] 輸出排序結果 @layout open:visualizer
    for (int x : arr) cout << x << " ";  //@ @guide 輸出過程中的陣列 {arr} @tts [next] 輸出陣列 {arr} @layout open:visualizer
    cout << endl;  //@ @guide 輸出結束 @tts [continue] 程式結束 @layout sidebar:0
    return 0;  //@ @guide 回傳 0 @tts [continue] 程式正常結束 @layout sidebar:0
}