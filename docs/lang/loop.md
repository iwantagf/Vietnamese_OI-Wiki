Đôi khi, chúng ta cần thực hiện một việc rất nhiều lần; để không phải viết quá nhiều đoạn mã lặp lại, chúng ta cần dùng vòng lặp.

Đôi khi, số lần lặp không phải là một hằng số, khi đó ta không thể sao chép đoạn mã nhiều lần mà bắt buộc phải sử dụng vòng lặp.

## Câu lệnh for

Dưới đây là cấu trúc của câu lệnh for:

```cpp
for (Khởi tạo; Điều kiện; Cập nhật) {
  Thân vòng lặp;
}
```

Thứ tự thực thi:

![](images/for-loop.svg)

Ví dụ: Đọc vào $n$ số:

```cpp
for (int i = 1; i <= n; ++i) {
  cin >> a[i];
}
```

Trong ba phần của câu lệnh for, bất kỳ phần nào cũng có thể được lược bỏ. Trong đó, nếu lược bỏ điều kiện kiểm tra, điều đó tương đương với việc điều kiện luôn đúng.

## Câu lệnh while

Dưới đây là cấu trúc của câu lệnh while:

```cpp
while (Điều kiện) {
  Thân vòng lặp;
}
```

Thứ tự thực thi:

![](images/while-loop.svg)

Ví dụ: Kiểm chứng giả thuyết 3x+1:

```cpp
while (x > 1) {
  if (x % 2 == 1) {
    x = 3 * x + 1;
  } else {
    x = x / 2;
  }
}
```

## Câu lệnh do...while

Dưới đây là cấu trúc của câu lệnh do...while:

```cpp
do {
  Thân vòng lặp;
} while (Điều kiện);
```

Thứ tự thực thi:

![](images/do-while-loop.svg)

Điểm khác biệt so với câu lệnh while là câu lệnh do...while thực thi thân vòng lặp trước rồi mới kiểm tra điều kiện.

Ví dụ: Duyệt các hoán vị:

```cpp
do {
  // do something...
} while (next_permutation(a + 1, a + n + 1));
```

## Mối liên hệ giữa ba câu lệnh

```cpp
// Câu lệnh for

for (statement1; statement2; statement3) {
  statement4;
}

// Câu lệnh while

statement1;
while (statement2) {
  statement4;
  statement3;
}
```

Khi trong `statement4` không có câu lệnh `continue` (xem bên dưới), hai cách viết này tương đương nhau, nhưng cách viết thứ hai rất ít được sử dụng.

```cpp
// Câu lệnh while

statement1;
while (statement2) {
  statement1;
}

// Câu lệnh do...while

do {
  statement1;
} while (statement2);
```

Khi trong `statement1` không có câu lệnh `continue`, hai cách này cũng tương đương nhau.

```cpp
while (1) {
  // do something...
}

for (;;) {
  // do something...
}
```

Cả hai cách viết này đều tạo thành vòng lặp vô hạn. (Có thể dùng `break` (xem bên dưới) để thoát.)

Có thể thấy ba câu lệnh có thể thay thế cho nhau, nhưng nhìn chung việc lựa chọn câu lệnh tuân theo các nguyên tắc sau:

1.  Khi quá trình lặp có một bước tăng cố định (thường gặp nhất là duyệt), sử dụng câu lệnh for;
2.  Khi chỉ xác định điều kiện dừng của vòng lặp, sử dụng câu lệnh while;
3.  Khi dùng câu lệnh while mà cần thực thi thân vòng lặp trước rồi mới kiểm tra điều kiện, sử dụng câu lệnh do...while. Cách này nhìn chung ít dùng, tình huống thường gặp là nhập dữ liệu từ người dùng.

## Câu lệnh break và continue

Tác dụng của câu lệnh break là thoát khỏi vòng lặp.

Tác dụng của câu lệnh continue là bỏ qua phần còn lại của thân vòng lặp. Dưới đây là ví dụ minh họa việc sử dụng câu lệnh continue trong câu lệnh do...while:

```cpp
do {
  // do something...
  continue;  // Tương đương với goto END;
// do something...
END:;
} while (statement);

```

Cả câu lệnh break và continue đều có thể được sử dụng trong thân của cả ba loại vòng lặp.

Thông thường, câu lệnh break và continue được dùng để làm cho logic của mã nguồn rõ ràng hơn, ví dụ:

```cpp
// Logic kém rõ ràng, các tầng ngoặc nhọn phức tạp

for (int i = 1; i <= n; ++i) {
  if (i != x) {
    for (int j = 1; j <= n; ++j) {
      if (j != x) {
        // do something...
      }
    }
  }
}

// Logic rõ ràng hơn, các tầng ngoặc nhọn đơn giản, mạch lạc

for (int i = 1; i <= n; ++i) {
  if (i == x) continue;
  for (int j = 1; j <= n; ++j) {
    if (j == x) continue;
    // do something...
  }
}
```

```cpp
// Điều kiện kiểm tra của câu lệnh for phức tạp, không thể hiện bản chất "duyệt"

for (int i = l; i <= r && i % 10 != 0; ++i) {
  // do something...
}

// Câu lệnh for dùng để duyệt, break dùng để xác định "dừng lại khi nào"

for (int i = l; i <= r; ++i) {
  if (i % 10 == 0) break;
  // do something...
}
```

```cpp
// Câu lệnh bị lặp lại, thứ tự thiếu tự nhiên

statement1;
while (statement3) {
  statement2;
  statement1;
}

// Không lặp lại câu lệnh, thứ tự tự nhiên

while (1) {
  statement1;
  if (!statement3) break;
  statement2;
}
```
