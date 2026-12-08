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
    int n = arr.size();         //@ @guide [初始化#blue] n={n} @tts [next] 先把陣列長度存進 n，目前 n={n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide [外層迴圈#blue] i={i} @tts [next] 開始第 {i} 輪，每輪把最大的數推到最右邊 | @2 [next] 這一輪結束，看還有沒有下一輪
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide [內層迴圈#blue] j={j} @tts [next] 開始內層迴圈，目前比較到第 {j} 個位置 | @2 [next] 這一輪內層結束，看還有沒有下一輪
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]:orange} {arr[j + 1]:lime} @tts [next] 比較相鄰兩格：前面 {arr[j]} 跟後面 {arr[j + 1]} | @2 [next] 這次比較結束，看還有沒有下一組
                swap(arr[j], arr[j + 1]);   //@ @guide {arr} @tts [next] 前面比後面大，交換這兩個數字 | @2 [next] 這次不需要交換，繼續往右走
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};    //@ @guide {arr} @tts [next] 準備要排序的陣列，目前內容是 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);    //@ @guide {arr} @tts [step-in] 開始執行泡沫排序，讓我們進入函式看看 | @2 [next] 排序結束，回到 main
    cout << "排序後：";   //@ @guide {arr} @tts [next] 排序完成，準備輸出結果
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 逐個輸出陣列裡的數字
    cout << endl;   //@ @guide {arr} @tts [next] 換行，排序結果輸出完畢
    return 0;   //@ @guide {arr} @tts [continue] 程式結束，最終陣列內容是 {arr} @layout sidebar:60 open:container
}