Checker, tức [Special Judge](../special-judge.md), được dùng để kiểm tra xem đáp án có hợp lệ hay không. Sử dụng Testlib giúp chúng ta bỏ qua nhiều bước kiểm tra phức tạp, làm cho việc viết checker trở nên đơn giản hơn nhiều.

Checker đọc tên tệp đầu vào (input), tên tệp đầu ra của thí sinh (output) và tên tệp đáp án chuẩn (answer) từ tham số dòng lệnh, xác định xem đầu ra của thí sinh có chính xác không và trả về một kết quả được định nghĩa trước:

Vui lòng đọc [Tổng quan](./general.md) trước khi đọc tiếp phần dưới đây.

## Ví dụ đơn giản

???+ note "Đề bài"
    Cho hai số nguyên $a,b$ ($-1000 \le a,b \le 1000$), hãy in ra tổng của chúng.

Bài này rõ ràng không cần checker đúng không, nhưng nếu nhất thiết phải có thì cũng có thể viết một cái như sau:

```cpp
#include "testlib.h"

int main(int argc, char* argv[]) {
  registerTestlibCmd(argc, argv);

  int pans = ouf.readInt(-2000, 2000, "sum of numbers");

  // Giả sử đáp án chuẩn là đúng, không kiểm tra phạm vi của nó
  // Sau này chúng ta sẽ thấy điều này không hợp lý
  int jans = ans.readInt();

  if (pans == jans)
    quitf(_ok, "The sum is correct.");
  else
    quitf(_wa, "The sum is wrong: expected = %d, found = %d", jans, pans);
}
```

## Viết hàm readAns

Giả sử bạn có một bài toán mà cả đầu vào và đầu ra đều có rất nhiều số, ví dụ: Cho một đồ thị DAG, hãy tìm đường đi dài nhất từ $s$ đến $t$ và in ra đường đi đó (có thể có nhiều đường đi, in ra một đường bất kỳ).

Dưới đây là một ví dụ về checker **không tốt**.

### Cài đặt không tốt

```cpp
#include "testlib.h"
//
#include <map>
#include <vector>
using namespace std;

map<pair<int, int>, int> edges;

int main(int argc, char* argv[]) {
  registerTestlibCmd(argc, argv);
  int n = inf.readInt();  // Không cần readSpace() hay readEoln()
  int m = inf.readInt();  // vì không cần kiểm tra tính hợp lệ của đầu vào chuẩn
                          // trong checker (đã có validator)
  for (int i = 0; i < m; i++) {
    int a = inf.readInt();
    int b = inf.readInt();
    int w = inf.readInt();
    edges[make_pair(a, b)] = edges[make_pair(b, a)] = w;
  }
  int s = inf.readInt();
  int t = inf.readInt();

  // Đọc đáp án chuẩn
  int jvalue = 0;
  vector<int> jpath;
  int jlen = ans.readInt();
  for (int i = 0; i < jlen; i++) {
    jpath.push_back(ans.readInt());
  }
  for (int i = 0; i < jlen - 1; i++) {
    jvalue += edges[make_pair(jpath[i], jpath[i + 1])];
  }

  // Đọc đầu ra của thí sinh
  int pvalue = 0;
  vector<int> ppath;
  vector<bool> used(n);
  int plen = ouf.readInt(
      2, n, "number of vertices");  // Ít nhất bao gồm hai đỉnh s và t
  for (int i = 0; i < plen; i++) {
    int v = ouf.readInt(1, n, format("path[%d]", i + 1).c_str());
    if (used[v - 1])  // Kiểm tra mỗi cạnh có chỉ được dùng một lần không
      quitf(_wa, "vertex %d was used twice", v);
    used[v - 1] = true;
    ppath.push_back(v);
  }
  // Kiểm tra tính hợp lệ của điểm đầu và điểm cuối
  if (ppath.front() != s)
    quitf(_wa, "path doesn't start in s: expected s = %d, found %d", s,
          ppath.front());
  if (ppath.back() != t)
    quitf(_wa, "path doesn't finish in t: expected t = %d, found %d", t,
          ppath.back());
  // Kiểm tra giữa các đỉnh kề nhau có cạnh nối không
  for (int i = 0; i < plen - 1; i++) {
    if (edges.find(make_pair(ppath[i], ppath[i + 1])) == edges.end())
      quitf(_wa, "there is no edge (%d, %d) in the graph", ppath[i],
            ppath[i + 1]);
    pvalue += edges[make_pair(ppath[i], ppath[i + 1])];
  }

  if (jvalue != pvalue)
    quitf(_wa, "jury has answer %d, participant has answer %d", jvalue, pvalue);
  else
    quitf(_ok, "answer = %d", pvalue);
}
```

Checker này có hai vấn đề chính:

1.  Nó mặc định đáp án chuẩn là đúng. Nếu đầu ra của thí sinh tối ưu hơn đáp án chuẩn, nó sẽ bị chấm là WA, điều này không ổn. Đồng thời, nếu đáp án chuẩn không hợp lệ, nó cũng sẽ báo WA. Đối với cả hai trường hợp này, cách xử lý đúng là phải trả về trạng thái Fail.
2.  Mã nguồn đọc đáp án chuẩn và đọc đầu ra của thí sinh bị lặp lại. Trong bài này việc viết hai lần phần đọc không quá lớn, chỉ cần một vòng lặp `for`; nhưng nếu một bài toán có đầu ra rất phức tạp, điều đó sẽ khiến cấu trúc checker của bạn trở nên lộn xộn. Việc lặp code sẽ làm giảm đáng kể khả năng bảo trì, khiến bạn gặp khó khăn khi debug hoặc sửa đổi định dạng.

Cách đọc đáp án chuẩn và đầu ra của thí sinh là hoàn toàn giống nhau, đó là lý do chúng ta thường viết một hàm đọc nhận luồng (stream) làm tham số.

### Cài đặt tốt

```cpp
// clang-format off

#include "testlib.h"
#include <map>
#include <vector>
using namespace std;

map<pair<int, int>, int> edges;
int n, m, s, t;

// Hàm này nhận một luồng (stream), đọc dữ liệu từ đó
// kiểm tra tính hợp lệ của đường đi và trả về độ dài đường đi
// Khi stream là ans, mọi lời gọi stream.quitf(_wa, ...)
// và các hàm readXxx() thất bại đều sẽ trả về _fail thay vì _wa
// Nói cách khác, nếu đầu ra không hợp lệ, đối với luồng đầu ra thí sinh nó sẽ trả về _wa,
// còn đối với luồng đáp án chuẩn nó sẽ trả về _fail
int readAns(InStream& stream) {
  // Đọc đầu ra
  int value = 0;
  vector<int> path;
  vector<bool> used(n);
  int len = stream.readInt(2, n, "number of vertices");
  for (int i = 0; i < len; i++) {
    int v = stream.readInt(1, n, format("path[%d]", i + 1).c_str());
    if (used[v - 1]) {
      stream.quitf(_wa, "vertex %d was used twice", v);
    }
    used[v - 1] = true;
    path.push_back(v);
  }
  if (path.front() != s)
    stream.quitf(_wa, "path doesn't start in s: expected s = %d, found %d", s,
                 path.front());
  if (path.back() != t)
    stream.quitf(_wa, "path doesn't finish in t: expected t = %d, found %d", t,
                 path.back());
  for (int i = 0; i < len - 1; i++) {
    if (edges.find(make_pair(path[i], path[i + 1])) == edges.end())
      stream.quitf(_wa, "there is no edge (%d, %d) in the graph", path[i],
                   path[i + 1]);
    value += edges[make_pair(path[i], path[i + 1])];
  }
  return value;
}

int main(int argc, char* argv[]) {
  registerTestlibCmd(argc, argv);
  n = inf.readInt();
  m = inf.readInt();
  for (int i = 0; i < m; i++) {
    int a = inf.readInt();
    int b = inf.readInt();
    int w = inf.readInt();
    edges[make_pair(a, b)] = edges[make_pair(b, a)] = w;
  }
  int s = inf.readInt();
  int t = inf.readInt();
  
  int jans = readAns(ans);
  int pans = readAns(ouf);
  if (jans > pans)
    quitf(_wa, "jury has the better answer: jans = %d, pans = %d\n", jans,
          pans);
  else if (jans == pans)
    quitf(_ok, "answer = %d\n", pans);
  else  // (jans < pans)
    quitf(_fail, ":( participant has the better answer: jans = %d, pans = %d\n",
          jans, pans);
}
```

Lưu ý rằng cách viết này đồng thời kiểm tra xem đáp án chuẩn có hợp lệ hay không, giúp chương trình checker ngắn gọn hơn, dễ hiểu và dễ debug hơn. Cách viết này cũng áp dụng tốt cho các bài toán yêu cầu in ra YES (kèm theo phương án nào đó) hoặc NO.

???+ note "Note"
    Sử dụng hàm `InStream::ensure/ensuref()` có thể kiểm tra một số ràng buộc một cách gọn gàng hơn. Ví dụ, các dòng 23 đến 25 ở trên cũng có thể được viết tương đương như sau:
    
    ```cpp
    stream.ensuref(!used[v - 1], "vertex %d was used twice", v);
    ```

???+ warning "Warning"
    Vui lòng tránh gọi hàm **toàn cục** `::ensure/ensuref()` trong `readAns`, điều này sẽ dẫn đến việc trả về `_fail` đối với một số đầu ra của thí sinh lẽ ra phải bị chấm là WA, gây ra lỗi.

## Lời khuyên và các lỗi thường gặp

-   Hãy viết hàm `readAns`, nó thực sự giúp checker của bạn trở nên tuyệt vời hơn rất nhiều.

-   Khi đọc đầu ra của thí sinh, hãy luôn giới hạn phạm vi thật chặt chẽ. Nếu một số biến bị quên giới hạn phạm vi và được dùng làm tham số nào đó, checker của bạn có thể chấm sai hoặc bị RE, v.v.

    -   Ví dụ không tốt

    ```cpp
    // ....
    int k = ouf.readInt();
    vector<int> lst;
    for (int i = 0; i < k; i++)  // k = 0 và k = -5 ở đây có tác dụng giống nhau
                                 // (không đi vào thân vòng lặp)
      lst.push_back(ouf.readInt());
    // Nhưng chúng ta không muốn chấp nhận một danh sách có độ dài -5, đúng không?
    // ....
    int pos = ouf.readInt();
    int x = A[pos];
    // Có thể sẽ có người in ra -42, 2147483456 hoặc một số không hợp lệ khác khiến
    // checker bị RE
    ```

    -   Ví dụ tốt

    ```cpp
    // ....
    int k = ouf.readInt(0, n);  // Độ dài không hợp lệ sẽ bị chấm WA ngay lập tức
                                // thay vì tiếp tục kiểm tra gây RE
    vector<int> lst;
    for (int i = 0; i < k; i++) lst.push_back(ouf.readInt());
    // ....
    int pos = ouf.readInt(
        0, (int)A.size() - 1);  // Tránh lỗi vượt quá phạm vi (out of range)
    int x = A[pos];
    // ....
    ```

-   Sử dụng tên mô tả (alias) cho các phần tử.

-   Khác với validator, checker không cần kiểm tra kỹ các ký tự khoảng trắng. Ví dụ, đối với một checker so sánh các số nguyên theo thứ tự, chúng ta chỉ cần kiểm tra xem các số nguyên do thí sinh in ra và các số nguyên trong đáp án có bằng nhau tương ứng hay không; còn các vấn đề định dạng như thí sinh in mỗi số một dòng hay in tất cả trên một dòng thì checker của chúng ta không cần quan tâm.

## Cách sử dụng

Thông thường chúng ta không cần chạy nó ở máy cục bộ, trình chấm bài/OJ sẽ làm giúp chúng ta tất cả những việc này. Nếu cần, bạn có thể chạy trên dòng lệnh theo định dạng sau:

```bash
./checker <input-file> <output-file> <answer-file> [<report-file> [<-appes>]]
```

## Một số checker có sẵn

Trong nhiều trường hợp, công việc của checker rất đơn giản (như kiểm tra số nguyên in ra có đúng không, số thực in ra có thỏa mãn yêu cầu độ chính xác không), [Testlib](https://github.com/MikeMirzayanov/testlib/tree/master/checkers) đã cài đặt sẵn các checker này và bạn có thể sử dụng trực tiếp.

Một số checker thường dùng gồm:

-   ncmp: so sánh các số nguyên 64-bit theo thứ tự.
-   rcmp4: so sánh các số thực theo thứ tự, sai số tối đa chấp nhận được (sai số tuyệt đối hoặc sai số tương đối) không vượt quá $10^{-4}$ (ngoài ra còn có rcmp6, rcmp9, v.v. với các mức yêu cầu độ chính xác khác nhau, cách dùng tương tự rcmp4).
-   wcmp: so sánh các string theo thứ tự (không chứa khoảng trắng, ký tự xuống dòng hoặc các ký tự trắng khác).
-   yesno: so sánh YES và NO, không phân biệt chữ hoa chữ thường.

    **Bài viết này chủ yếu được dịch từ [Checkers with testlib.h - Codeforces](https://codeforces.com/blog/entry/18431). Kho lưu trữ GitHub của `testlib.h` là [MikeMirzayanov/testlib](https://github.com/MikeMirzayanov/testlib).**
