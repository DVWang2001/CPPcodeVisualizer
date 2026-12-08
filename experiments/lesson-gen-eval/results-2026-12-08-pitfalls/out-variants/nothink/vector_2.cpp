#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先算出陣列長度 n={n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：從左走到右，目前比較第 {j} 格 @tts [next] 開始內層迴圈，從左邊開始比 | @2 [next] 這一輪走完了，看還有沒有下一個 j @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]:orange} {arr[j+1]:lime} 相鄰兩格比大小 @tts [next] 第 {j} 格 {arr[j]} 跟第 {j+1} 格 {arr[j+1]} 比，前面比後面大嗎 | @2 [next] 比完這一組，繼續看下一組 @layout pop:arr:orange pop:arr:lime
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:lightblue} {arr[j+1]:lightblue} 交換兩格 @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換順序 | @2 [next] 不用交換，順序已經對了 @layout pull:arr:orange,lime->lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};    //@ @guide {arr} 待排序的陣列 @tts [next] 準備好陣列 {arr}，要來排序了 @layout sidebar:55 open:container close:locals
    bubbleSort(arr);                //@ @guide {arr} 排序完成 @tts [step-in] 開始泡沫排序，讓我們進去看看 | @2 [next] 排序結束，回到 main @layout sidebar:50 open:callgraph,container
    cout << "排序後：";             //@ @guide {arr} 最終結果 @tts [next] 印出排序後的結果 @layout sidebar:40 open:container
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 逐個印出陣列內容 @layout sidebar:40 open:container
    cout << endl;                   //@ @guide {arr} @tts [next] 換行 @layout sidebar:40 open:container
    return 0;                       //@ @guide {arr} @tts [continue] 排序完成，程式結束 @layout sidebar:40 open:container
}