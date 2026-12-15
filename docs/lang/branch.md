Mặc định chương trình thực thi tuần tự theo thứ tự mã nguồn; khi cần thực thi có chọn lọc một số câu lệnh nhất định, ta phải sử dụng câu lệnh rẽ nhánh. Lựa chọn câu lệnh rẽ nhánh phù hợp có thể nâng cao hiệu quả của chương trình.

## Câu lệnh if

### Câu lệnh if cơ bản

Dưới đây là cấu trúc của câu lệnh if cơ bản.

```cpp
if (条件) {
  主体;
}
```

Câu lệnh if đánh giá giá trị của điều kiện; nếu kết quả là đúng (khác 0) thì thực thi câu lệnh, ngược lại thì không thực thi.

Nếu phần thân chỉ có một câu lệnh, có thể lược bỏ cặp dấu ngoặc nhọn.

### Câu lệnh if...else

```cpp
if (条件) {
  主体1;
} else {
  主体2;
}
```

Câu lệnh if...else tương tự như câu lệnh if, trong đó else không cần viết thêm điều kiện. Khi điều kiện của câu lệnh if được thỏa mãn thì thực thi các câu lệnh bên trong if, còn khi điều kiện của câu lệnh if không được thỏa mãn thì thực thi các câu lệnh bên trong else. Tương tự, khi phần thân chỉ có một câu lệnh, có thể lược bỏ cặp dấu ngoặc nhọn.

### Câu lệnh else if

```cpp
if (条件1) {
  主体1;
} else if (条件2) {
  主体2;
} else if (条件3) {
  主体3;
} else {
  主体4;
}
```

Câu lệnh else if là sự kết hợp giữa if và else, dùng để kiểm tra nhiều điều kiện và lựa chọn các nhánh câu lệnh khác nhau. Câu lệnh else cuối cùng không cần viết thêm điều kiện. Ví dụ, nếu điều kiện 1 đúng thì thực thi thân 1; nếu điều kiện 3 đúng trong khi điều kiện 1 và điều kiện 2 đều sai thì thực thi thân 3; chỉ khi tất cả các điều kiện đều sai mới thực thi thân 4.

Trên thực tế, điều này tương đương với việc nhánh else của câu lệnh if đầu tiên chỉ chứa một câu lệnh if duy nhất, sau khi lược bỏ dấu ngoặc nhọn thì viết nối tiếp nhau. Nếu các điều kiện ngang hàng nhau, cách viết này giúp logic mã nguồn rõ ràng hơn.

Về mặt logic, đoạn mã trên gần tương đương với phát biểu sau:

> Khi giải phương trình bậc hai một ẩn, mối quan hệ giữa nghiệm của phương trình và biệt thức như sau:
>
> -   Nếu ($\Delta<0$)
>     phương trình vô nghiệm;
> -   Ngược lại, nếu ($\Delta=0$)
>     phương trình có hai nghiệm thực bằng nhau (nghiệm kép);
> -   Ngược lại
>     phương trình có hai nghiệm thực phân biệt;

## Câu lệnh switch

```cpp
switch (选择句) {
  case 标签1:
    主体1;
  case 标签2:
    主体2;
  default:
    主体3;
}
```

Khi câu lệnh switch thực thi, trước tiên nó tính giá trị của biểu thức chọn, sau đó dựa vào giá trị đó để chọn nhãn tương ứng và bắt đầu thực thi từ vị trí của nhãn đó. Trong đó, biểu thức chọn phải là một biểu thức kiểu số nguyên, còn các nhãn đều phải là hằng số kiểu số nguyên. Ví dụ:

```cpp
int i = 1;  // Kiểu dữ liệu của i ở đây là kiểu số nguyên, thỏa mãn yêu cầu biểu
            // thức kiểu số nguyên

switch (i) {
  case 1:
    cout << "OI WIKI" << endl;
}
```

```cpp
char i = 'A';

// Kiểu dữ liệu của i ở đây là kiểu ký tự, nhưng char
// cũng thuộc kiểu số nguyên, thỏa mãn yêu cầu biểu thức kiểu số nguyên
switch (i) {
  case 'A':
    cout << "OI WIKI" << endl;
}
```

Câu lệnh switch cũng cần thêm câu lệnh break tùy theo nhu cầu để ngắt việc thực thi, nếu không sau khi chọn trúng case tương ứng, chương trình sẽ tiếp tục chạy toàn bộ các câu lệnh trong những case tiếp theo và trong default. Có thể xem ví dụ cụ thể dưới đây.

```cpp
char i = 'B';

switch (i) {
  case 'A':
    cout << "OI" << endl;
    break;

  case 'B':
    cout << "WIKI" << endl;

  default:
    cout << "Hello World" << endl;
}
```

Đoạn mã trên in ra `WIKI` và `Hello World`. Nếu không muốn chạy các câu lệnh ở những nhánh bên dưới, ta cần sử dụng break, ví dụ như sau.

```cpp
char i = 'B';

switch (i) {
  case 'A':
    cout << "OI" << endl;
    break;

  case 'B':
    cout << "WIKI" << endl;
    break;

  default:
    cout << "Hello World" << endl;
}
```

Đoạn mã trên in ra WIKI, vì break đã ngắt việc thực thi nên chương trình không tiếp tục chạy các câu lệnh tiếp theo. Câu lệnh cuối cùng không cần break vì bên dưới không còn câu lệnh nào nữa.

Các nhãn đầu vào không được trùng lặp, nhưng thứ tự có thể tùy ý; thứ tự xuất hiện của các case (bao gồm cả default) cũng tùy ý. Ví dụ:

```cpp
char i = 'B';

switch (i) {
  case 'B':
    cout << "WIKI" << endl;
    break;

  default:
    cout << "Hello World" << endl;
    break;

  case 'A':
    cout << "OI" << endl;
}
```

Trong các nhánh case của switch cũng có thể tùy chọn thêm cặp dấu ngoặc nhọn. Tuy nhiên, nếu cần khai báo biến bên trong câu lệnh switch thì bắt buộc phải thêm dấu ngoặc nhọn. Ví dụ:

```cpp
char i = 'B';

switch (i) {
  case 'A': {
    int i = 1, j = 2;
    cout << "OI" << endl;
    ans = i + j;
    break;
  }

  case 'B': {
    int qwq = 3;
    cout << "WIKI" << endl;
    ans = qwq * qwq;
    break;
  }

  default: {
    cout << "Hello World" << endl;
  }
}
```

??? note "Cách hiểu câu lệnh switch"
    Ở phần trên, chúng ta đã sử dụng nhiều cụm từ như "nhánh case", "mệnh đề case", nhưng trên thực tế ở tầng cài đặt bên dưới, switch tương đương với một tập hợp các câu lệnh nhảy (jump). Cũng chính vì vậy mới có kỹ thuật đặc biệt như Duff's Device; bạn đọc quan tâm có thể tự tìm hiểu thêm.
