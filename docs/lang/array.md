Mảng (Array) là một cấu trúc lưu trữ các đối tượng có cùng kiểu dữ liệu, trong đó các đối tượng không có tên riêng mà cần được truy cập theo vị trí. Độ dài của mảng là cố định và không thể thay đổi tùy ý.

## Khai báo mảng

Cú pháp khai báo mảng có dạng `a[d]`, trong đó `a` là tên của mảng, `d` là số lượng phần tử trong mảng. Giá trị của `d` phải được biết tại thời điểm biên dịch, tức là `d` phải là một biểu thức hằng nguyên (integer constant expression).

```cpp
unsigned int d1 = 42;
const int d2 = 42;
int arr1[d1];  // Lỗi: d1 không phải là biểu thức hằng
int arr2[d2];  // Đúng: arr2 là một mảng có độ dài 42
```

Không thể gán trực tiếp một mảng này cho một mảng khác:

```cpp
int arr1[3];
int arr2[3] = arr1;  // Lỗi
arr2 = arr1;         // Lỗi
```

Nên cố gắng khai báo các mảng lớn dưới dạng biến toàn cục. Bởi vì chương trình sẽ tạo biến cục bộ trên vùng nhớ stack; một mảng quá lớn (lớn hơn kích thước của stack) sẽ gây tràn stack, dẫn đến lỗi RE. Nếu khai báo mảng ở phạm vi toàn cục, mảng sẽ được tạo trong vùng nhớ tĩnh.

## Truy cập phần tử mảng

Có thể dùng toán tử chỉ số `[]` để truy cập phần tử mảng, chỉ số (tức là giá trị trong dấu ngoặc vuông) bắt đầu từ 0. Lấy ví dụ một mảng gồm 10 phần tử, chỉ số của nó là từ 0 đến 9, chứ không phải từ 1 đến 10. Tuy nhiên trong OI, để thuận tiện khi sử dụng, chúng ta thường khai báo mảng lớn hơn một chút, bỏ qua phần tử đầu tiên và bắt đầu truy cập phần tử mảng từ chỉ số 1.

Ví dụ 1: Đọc một số nguyên $n$ từ đầu vào chuẩn, sau đó đọc $n$ số và lưu vào mảng. Trong đó, $n\leq 1000$.

```cpp
#include <iostream>
using namespace std;

int arr[1001];  // Phạm vi chỉ số của mảng arr là [0, 1001)

int main() {
  int n;
  cin >> n;
  for (int i = 1; i <= n; ++i) {
    cin >> arr[i];
  }
}
```

Ví dụ 2: (Tiếp theo Ví dụ 1) Tính tổng các phần tử trong mảng `arr` và in ra kết quả. Giả sử tổng của tất cả các phần tử trong mảng nhỏ hơn hoặc bằng $2^{31} - 1$.

```cpp
#include <iostream>
using namespace std;

int arr[1001];

int main() {
  int n;
  cin >> n;
  for (int i = 1; i <= n; ++i) {
    cin >> arr[i];
  }

  int sum = 0;
  for (int i = 1; i <= n; ++i) {
    sum += arr[i];
  }

  printf("%d\n", sum);
  return 0;
}
```

### Truy cập chỉ số ngoài phạm vi

Chỉ số $\mathit{idx}$ của mảng cần thỏa mãn $0\leq \mathit{idx}< \mathit{size}$. Nếu chỉ số vượt quá phạm vi, hành vi sẽ không xác định (Undefined Behavior), có thể dẫn đến những hậu quả không lường trước được, chẳng hạn như lỗi phân đoạn (Segmentation Fault), hoặc ghi đè lên các biến ngoài ý muốn, v.v.

## Mảng nhiều chiều

Bản chất của mảng nhiều chiều là "mảng của các mảng", tức là phần tử của mảng bên ngoài là một mảng. Để định nghĩa mảng hai chiều cần hai kích thước: độ dài của mảng ngoài và độ dài của mảng bên trong. Khi truy cập mảng hai chiều cần viết hai chỉ số:

```cpp
int arr[3][4];  // Một mảng có độ dài 3, các phần tử của nó là "mảng độ dài 4
                // gồm các phần tử kiểu int"
arr[2][1] = 1;  // Truy cập mảng hai chiều
```

Chúng ta thường sử dụng vòng lặp for lồng nhau để xử lý mảng hai chiều.

Ví dụ: Đọc từ đầu vào chuẩn hai số $n$ và $m$, lần lượt biểu thị chiều cao và chiều rộng của một bức ảnh đen trắng, thỏa mãn $n,m\leq 1000$. Trong $n$ dòng dữ liệu tiếp theo, mỗi dòng có $m$ số cách nhau bởi dấu cách, đại diện cho giá trị độ sáng tại vị trí đó. Bây giờ chúng ta đọc bức ảnh này và lưu vào mảng hai chiều.

```cpp
const int MAXN = 1001;
int pic[MAXN][MAXN];
int n, m;

cin >> n >> m;
for (int i = 1; i <= n; ++i)
  for (int j = 1; j <= m; ++j) cin >> pic[i][j];
```

Tương tự, bạn có thể định nghĩa mảng ba chiều, bốn chiều và các mảng có số chiều cao hơn.
