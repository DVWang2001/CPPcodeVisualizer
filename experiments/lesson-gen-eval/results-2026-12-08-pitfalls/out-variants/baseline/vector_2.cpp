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
    int n = arr.size();         //@ @guide {n} {arr} @tts [next] 進入 bubbleSort，陣列長度 n={n}，目前內容 {arr} @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {  //@ @guide {i} {arr} @tts [next] 外層迴圈，目前 i={i} @layout sidebar:55 open:container
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide {j} {arr} @tts [next] 內層迴圈，目前 j={j} @layout sidebar:55 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]} {arr[j+1]} @tts [next] 判斷 {arr[j]} 是否大於 {arr[j+1]}，大於就交換 @layout sidebar:55 open:container
                swap(arr[j], arr[j + 1]);  //@ @guide {arr} @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換它們，陣列變成 {arr} @layout sidebar:55 open:container
            }
        }
    }
}  //@ @guide {arr} @tts [next] bubbleSort 執行完畢，陣列已排序，準備回到 main @layout sidebar:55 open:container

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide {arr} @tts [next] 宣告陣列 arr，初始內容是 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);  //@ @guide [進入 bubbleSort#blue] {arr} @tts [step-in] 從 main 呼叫 bubbleSort，準備對 {arr} 進行泡沫排序 | @2 [next] bubbleSort 回來了，arr 現在是 {arr} @layout sidebar:50 open:callgraph,container
    cout << "排序後：";  //@ @tts [next] 列出排序結果 @layout sidebar:40 open:container close:callgraph
    for (int x : arr) cout << x << " ";  //@ @guide {arr} @tts [next] 列印陣列中的元素 @layout sidebar:40 open:container
    cout << endl;  //@ @tts [next] 換行 @layout sidebar:40 open:container
    return 0;  //@ @tts [next] 程式即將結束 @layout sidebar:40 open:container
}  //@ @tts [continue] main 結束，程式執行完畢 @layout sidebar:40 open:container