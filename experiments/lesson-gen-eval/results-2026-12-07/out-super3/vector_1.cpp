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
    int n = arr.size();         //@ @guide [泡沫排序#blue] @tts [step-in] 進入泡沫排序，陣列長度是 | @2 [next] 再次進入， @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:55 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：比較第 {j} 與第 {j+1} 格 @tts [next] 開始一輪比較，從第 {j} 格開始 | @2 [next] 這一輪比較結束，看還有沒有下一輪 @layout sidebar:55 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide {arr[j]:orange} 與 {arr[j+1]:lime} 比大小 @tts [next] 比較第 {j} 格與第 {j+1} 格，前面比後面大嗎 | @2 [next] 比完，繼續往右走 @layout pop:arr:orange pop:arr:lime
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:lightblue} {arr[j+1]:lightblue} 交換 @tts [next] 前面比後面大，交換兩格 @layout pop:arr:lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide {arr} @tts [next] 準備陣列，目前內容是 {arr} @layout sidebar:55 open:container
    bubbleSort(arr);   //@ @guide {arr} @tts [step-in] 呼叫泡沫排序，讓陣列從小到大排好 | @2 [next] 排序完成，回到 main @layout sidebar:55 open:container
    cout << "排序後：";   //@ @guide {arr} @tts [next] 印出結果 @layout sidebar:55 open:container
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 逐一印出每個元素 | @2 [next] 印完 @layout sidebar:55 open:container
    cout << endl;   //@ @guide {arr} @tts [next] 換行 @layout sidebar:55 open:container
    return 0;   //@ @guide {arr} @tts [continue] 排序結束，程式執行完畢 @layout sidebar:55 open:container
}