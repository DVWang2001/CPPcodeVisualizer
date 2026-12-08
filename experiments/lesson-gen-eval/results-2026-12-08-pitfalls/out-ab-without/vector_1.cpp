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
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先把陣列長度存進 n，這裡 n 是 {n} @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束了，看還有沒有下一輪 @layout sidebar:55 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：從左走到右，目前比較第 {j} 格 @tts [next] 開始內層迴圈，從左邊開始比 | @2 [next] 這一輪走完了，看還有沒有下一個 j @layout sidebar:55 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide {arr[j]:orange} {arr[j+1]:lime} @tts [next] 比較相鄰兩格：左邊 {arr[j]}、右邊 {arr[j+1]} | @2 [next] 左邊比較大，要交換 | @3 [next] 左邊比較小，不用交換 @layout pop:arr:orange pop:arr:lime
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:lightblue} {arr[j+1]:lightblue} @tts [next] 左邊比右邊大，交換兩格 @layout pop:arr:lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide {arr} @tts [next] 準備要排序的陣列：{arr} @layout sidebar:55 open:container
    bubbleSort(arr);   //@ @guide {arr} @tts [step-in] 開始泡沫排序，進入 bubbleSort 函式 @layout sidebar:50 open:callgraph,container
    cout << "排序後：";   //@ @guide {arr} @tts [next] 排序結束，回到 main，準備印出結果 @layout sidebar:55 open:container
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 逐個印出陣列裡的數字 @layout sidebar:55 open:container
    cout << endl;   //@ @guide {arr} @tts [next] 換行，排序結果全部印完 @layout sidebar:55 open:container
    return 0;   //@ @guide {arr} @tts [continue] 程式結束 @layout sidebar:60 open:watch_table
}