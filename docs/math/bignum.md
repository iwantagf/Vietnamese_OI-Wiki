> Bản tóm tắt (TL;DR): Lấy template ở cuối bài……

## Định nghĩa

Tính toán độ chính xác tùy ý (Arbitrary-Precision Arithmetic), còn được gọi là tính toán số nguyên lớn (bignum), sử dụng một số cấu trúc thuật toán để hỗ trợ các phép toán giữa những số nguyên lớn hơn (giá trị số vượt quá kiểu số nguyên tích hợp sẵn của ngôn ngữ lập trình).

## Giới thiệu

Các bài toán số lớn bao gồm nhiều chi tiết nhỏ, và trong quá trình cài đặt cũng có nhiều điểm cần lưu ý.

Vì vậy hôm nay chúng ta hãy cùng nhau cài đặt một máy tính đơn giản nhé.

???+ note "Nhiệm vụ"
    Đầu vào: Một biểu thức có dạng `a <op> b`.
    
    -   `a`, `b` lần lượt là các số nguyên không âm hệ thập phân có độ dài không quá $1000$;
    -   `<op>` là một ký tự (`+`, `-`, `*` hoặc `/`), biểu thị phép toán.
    -   Giữa số nguyên và toán tử được ngăn cách bởi một dấu cách.
    
    Đầu ra: Kết quả phép toán.
    
    -   Đối với các phép toán `+`, `-`, `*`, xuất ra một dòng biểu thị kết quả;
    -   Đối với phép toán `/`, xuất ra hai dòng lần lượt biểu thị thương và số dư.
    -   Đảm bảo kết quả đều là số nguyên không âm.

## Lưu trữ

Thông thường người ta dùng string để biểu diễn số lớn, mỗi ký tự biểu diễn một chữ số thập phân. Do đó có thể nói, tính toán giá trị độ chính xác cao thực chất là một dạng xử lý string đặc biệt.

Khi đọc string vào, chữ số có hàng cao nhất nằm ở đầu string (vị trí chỉ số nhỏ). Nhưng theo thói quen, vị trí có chỉ số nhỏ nhất lại lưu **chữ số hàng thấp nhất**, tức là lưu string đảo ngược. Nguyên nhân của việc làm này là do độ dài của số có thể thay đổi, nhưng chúng ta muốn các chữ số có cùng trọng số luôn được căn thẳng hàng với nhau (ví dụ, muốn tất cả các chữ số hàng đơn vị đều ở chỉ số `[0]`, tất cả các chữ số hàng chục đều ở chỉ số `[1]`……); đồng thời, các phép cộng, trừ, nhân nói chung đều bắt đầu từ hàng đơn vị (hãy nhớ lại phép tính đặt tính ở tiểu học), tất cả những điều này đều mang lại lý do đầy đủ cho việc «lưu trữ đảo ngược».

Từ đây về sau chúng ta sẽ luôn tuân theo quy ước này. Định nghĩa một hằng số `LEN = 1004` biểu thị độ dài tối đa mà chương trình có thể chứa.

Từ đó không khó để viết mã đọc vào một số nguyên lớn:

```cpp
void clear(int a[]) {
  for (int i = 0; i < LEN; ++i) a[i] = 0;
}

void read(int a[]) {
  static char s[LEN + 1];
  scanf("%s", s);

  clear(a);

  int len = strlen(s);
  // Như đã nói ở trên, đảo ngược
  for (int i = 0; i < len; ++i) a[len - i - 1] = s[i] - '0';
  // s[i] - '0' chính là chữ số mà s[i] biểu diễn
  // Một số bạn có thể quen hiểu theo cách ord(s[i]) - ord('0') hơn
}
```

Khi xuất ra cũng xuất theo thứ tự ngược lại với lúc lưu trữ. Vì không muốn xuất ra các chữ số 0 đứng đầu (leading zeros), nên ở đây bắt đầu tìm từ hàng cao nhất đi xuống để tìm vị trí khác 0 đầu tiên, rồi xuất từ vị trí đó; điều kiện dừng là `i >= 1` chứ không phải `i >= 0` vì khi toàn bộ số bằng $0$ ta vẫn muốn xuất ra một ký tự `0`.

```cpp
void print(int a[]) {
  int i;
  for (i = LEN - 1; i >= 1; --i)
    if (a[i] != 0) break;
  for (; i >= 0; --i) putchar(a[i] + '0');
  putchar('\n');
}
```

Ghép lại là thành một chương trình nhại lại (đọc sao in vậy) hoàn chỉnh rồi.

??? note "`copycat.cpp`"
    ```cpp
    #include <cstdio>
    #include <cstring>
    
    constexpr int LEN = 1004;
    
    int a[LEN];
    
    void clear(int a[]) {
      for (int i = 0; i < LEN; ++i) a[i] = 0;
    }
    
    void read(int a[]) {
      static char s[LEN + 1];
      scanf("%s", s);
    
      clear(a);
    
      int len = strlen(s);
      for (int i = 0; i < len; ++i) a[len - i - 1] = s[i] - '0';
    }
    
    void print(int a[]) {
      int i;
      for (i = LEN - 1; i >= 1; --i)
        if (a[i] != 0) break;
      for (; i >= 0; --i) putchar(a[i] + '0');
      putchar('\n');
    }
    
    int main() {
      read(a);
      print(a);
    
      return 0;
    }
    ```

## Bốn phép toán cơ bản

Độ khó của bốn phép toán cơ bản cũng khác nhau. Đơn giản nhất là phép cộng và trừ số lớn, tiếp theo là phép nhân độ chính xác cao — độ chính xác đơn (kiểu `int` thông thường) và phép nhân độ chính xác cao — độ chính xác cao, cuối cùng là phép chia độ chính xác cao — độ chính xác cao.

Chúng ta sẽ lần lượt cài đặt tất cả các chức năng được yêu cầu theo thứ tự này.

### Phép cộng

Phép cộng số lớn thực chất chính là phép cộng đặt tính theo cột dọc.

![](./images/plus.svg)

Tức là bắt đầu từ hàng thấp nhất, cộng hai chữ số ở vị trí tương ứng của hai số hạng lại với nhau, và kiểm tra xem có đạt hoặc vượt quá $10$ hay không. Nếu có, ta xử lý nhớ (carry): tăng kết quả ở hàng cao hơn kế tiếp thêm $1$, và giảm kết quả ở hàng hiện tại đi $10$.

```cpp
void add(int a[], int b[], int c[]) {
  clear(c);

  // Trong cài đặt số lớn, thường đặt độ dài tối đa của mảng LEN lớn hơn một
  // chút so với đầu vào có thể có Sau đó bỏ qua vài vòng lặp cuối, làm như vậy
  // có thể lược bỏ được kha khá xử lý trường hợp biên Vì đầu vào thực tế không
  // vượt quá 1000 chữ số, nên ở đây lặp đến LEN - 1 = 1003 là đã đủ
  for (int i = 0; i < LEN - 1; ++i) {
    // Cộng các chữ số ở vị trí tương ứng
    c[i] += a[i] + b[i];
    if (c[i] >= 10) {
      // Nhớ sang hàng tiếp theo
      c[i + 1] += 1;
      c[i] -= 10;
    }
  }
}
```

Thử kết hợp với phần trước, ta có thể thu được một máy tính phép cộng.

??? note "`adder.cpp`"
    ```cpp
    #include <cstdio>
    #include <cstring>
    
    constexpr int LEN = 1004;
    
    int a[LEN], b[LEN], c[LEN];
    
    void clear(int a[]) {
      for (int i = 0; i < LEN; ++i) a[i] = 0;
    }
    
    void read(int a[]) {
      static char s[LEN + 1];
      scanf("%s", s);
    
      clear(a);
    
      int len = strlen(s);
      for (int i = 0; i < len; ++i) a[len - i - 1] = s[i] - '0';
    }
    
    void print(int a[]) {
      int i;
      for (i = LEN - 1; i >= 1; --i)
        if (a[i] != 0) break;
      for (; i >= 0; --i) putchar(a[i] + '0');
      putchar('\n');
    }
    
    void add(int a[], int b[], int c[]) {
      clear(c);
    
      for (int i = 0; i < LEN - 1; ++i) {
        c[i] += a[i] + b[i];
        if (c[i] >= 10) {
          c[i + 1] += 1;
          c[i] -= 10;
        }
      }
    }
    
    int main() {
      read(a);
      read(b);
    
      add(a, b, c);
      print(c);
    
      return 0;
    }
    ```

### Phép trừ

Phép trừ số lớn cũng chính là phép trừ đặt tính theo cột dọc.

![](./images/subtraction.svg)

Trừ từng chữ số bắt đầu từ hàng đơn vị, nếu gặp trường hợp âm thì mượn $1$ từ hàng cao hơn kế tiếp. Ý tưởng tổng thể hoàn toàn giống với phép cộng.

```cpp
void sub(int a[], int b[], int c[]) {
  clear(c);

  for (int i = 0; i < LEN - 1; ++i) {
    // Trừ từng chữ số
    c[i] += a[i] - b[i];
    if (c[i] < 0) {
      // Mượn
      c[i + 1] -= 1;
      c[i] += 10;
    }
  }
}
```

Thay thế `add()` trong chương trình trước bằng `sub()`, ta sẽ có một máy tính phép trừ.

??? note "`subtractor.cpp`"
    ```cpp
    #include <cstdio>
    #include <cstring>
    
    constexpr int LEN = 1004;
    
    int a[LEN], b[LEN], c[LEN];
    
    void clear(int a[]) {
      for (int i = 0; i < LEN; ++i) a[i] = 0;
    }
    
    void read(int a[]) {
      static char s[LEN + 1];
      scanf("%s", s);
    
      clear(a);
    
      int len = strlen(s);
      for (int i = 0; i < len; ++i) a[len - i - 1] = s[i] - '0';
    }
    
    void print(int a[]) {
      int i;
      for (i = LEN - 1; i >= 1; --i)
        if (a[i] != 0) break;
      for (; i >= 0; --i) putchar(a[i] + '0');
      putchar('\n');
    }
    
    void sub(int a[], int b[], int c[]) {
      clear(c);
    
      for (int i = 0; i < LEN - 1; ++i) {
        c[i] += a[i] - b[i];
        if (c[i] < 0) {
          c[i + 1] -= 1;
          c[i] += 10;
        }
      }
    }
    
    int main() {
      read(a);
      read(b);
    
      sub(a, b, c);
      print(c);
    
      return 0;
    }
    ```

Thử xem nào, nhập `1 2`——xuất ra `/9999999`, ủa sao **OI Wiki** này lại đưa cho mình một đoạn code giả vậy……

Thực tế là đoạn code trên chỉ xử lý được trường hợp số bị trừ $a$ lớn hơn hoặc bằng số trừ $b$. Việc xử lý trường hợp số bị trừ nhỏ hơn số trừ, tức là khi $a < b$, rất đơn giản.

$a - b = -(b - a)$

Để tính giá trị của $b - a$, vì có $b > a$, ta có thể gọi hàm `sub` trong đoạn code trên với cách viết là `sub(b, a, c)`. Để thu được giá trị của $a - b$, chỉ cần thêm dấu trừ vào trước kết quả là được.

### Phép nhân

#### Độ chính xác cao — Độ chính xác đơn

Phép nhân số lớn chính là đặt tính…… khoan đã, khoan đã!

Trước tiên hãy xét một trường hợp đơn giản: một trong hai thừa số là kiểu `int` thông thường. Có cách xử lý nào đơn giản không?

Một ý tưởng trực quan là nhân trực tiếp từng chữ số của $a$ với $b$. Xét về mặt giá trị, phương pháp này đúng, nhưng nó không tuân thủ cách biểu diễn thập phân, do đó cần sắp xếp lại nó về dạng bình thường.

Khi sắp xếp lại, ta cũng bắt đầu từ hàng đơn vị và xử lý nhớ lên từng hàng một. Tuy nhiên, phần nhớ ở đây có thể rất lớn, thậm chí lớn hơn $9$ rất nhiều, vì tích ở mỗi hàng đều có thể đạt tới bậc $9b$. Do đó phần nhớ ở đây không thể đơn giản thực hiện phép `-10` nữa, mà phải tính thông qua thương và số dư của phép chia cho $10$. Chi tiết xem trong chú thích code, cũng có thể tham khảo hình dưới đây minh họa quá trình tính tích số lớn $1337$ nhân với số thường $42$.

![](./images/multiplication-short.svg)

Tất nhiên, cũng chính vì lý do này, phương pháp này cần đặc biệt chú ý đến phạm vi của thừa số $b$. Nếu nó cùng bậc với $10^9$ (hoặc cận trên của kiểu số nguyên tương ứng), thì cần thận trọng khi sử dụng phép nhân độ chính xác cao — độ chính xác đơn.

```cpp
void mul_short(int a[], int b, int c[]) {
  clear(c);

  for (int i = 0; i < LEN - 1; ++i) {
    // Nhân trực tiếp chữ số thứ i của a với thừa số, rồi cộng vào kết quả
    c[i] += a[i] * b;

    if (c[i] >= 10) {
      // Xử lý nhớ
      // c[i] / 10 tức thương của phép chia trở thành giá trị tăng thêm của phần
      // nhớ
      c[i + 1] += c[i] / 10;
      // Còn c[i] % 10 tức số dư của phép chia trở thành giá trị giữ lại ở hàng
      // hiện tại
      c[i] %= 10;
    }
  }
}
```

#### Độ chính xác cao — Độ chính xác cao

Nếu cả hai thừa số đều là số lớn, thì phép nhân đặt tính lại có thể phát huy tác dụng rồi.

Hãy nhớ lại từng bước của phép nhân đặt tính, thực chất là tính tổng của nhiều số hạng $a \times b_i \times 10^i$. Ví dụ khi tính $1337 \times 42$, thứ ta tính chính là $1337 \times 2 \times 10^0 + 1337 \times 4 \times 10^1$.

Do đó có thể tách $b$ thành tất cả các chữ số của nó, trong đó mỗi chữ số đều là số độ chính xác đơn, nhân lần lượt chúng với $a$, rồi dịch sang trái đến vị trí tương ứng của mỗi chữ số và cộng lại sẽ được đáp án. Tất nhiên, cuối cùng cũng cần xử lý nhớ giống như ví dụ trên.

![](./images/multiplication-long.svg)

Lưu ý quá trình này không hoàn toàn giống với phép nhân đặt tính: thuật toán của chúng ta không nhớ ngay ở mỗi bước nhân, mà giữ kết quả ở vị trí tương ứng, cuối cùng mới xử lý nhớ một lượt, nhưng điều này không ảnh hưởng đến kết quả.

```cpp
void mul(int a[], int b[], int c[]) {
  clear(c);

  for (int i = 0; i < LEN - 1; ++i) {
    // Ở đây tính trực tiếp chữ số thứ i từ thấp đến cao của kết quả, đồng thời
    // xử lý luôn phần nhớ Vòng lặp thứ i cộng thêm vào c[i] tổng tất cả các
    // tích của a[p] và b[q] thỏa mãn p + q = i Hiệu quả của cách làm này giống
    // hệt việc thực hiện phép tính như hình trên rồi mới cộng tổng ở cuối, chỉ
    // là một cách cài đặt ngắn gọn hơn
    for (int j = 0; j <= i; ++j) c[i] += a[j] * b[i - j];

    if (c[i] >= 10) {
      c[i + 1] += c[i] / 10;
      c[i] %= 10;
    }
  }
}
```

### Phép chia

Một cách cài đặt phép chia số lớn chính là phép chia dài đặt tính.

![](./images/division.svg)

Phép chia dài đặt tính thực chất có thể coi như một quá trình trừ liên tiếp. Ví dụ việc tính chữ số hàng chục của thương trong hình trên có thể hiểu như sau: lấy $45$ trừ đi ba lần $12$ thì trở nên nhỏ hơn $12$, không thể trừ tiếp được nữa, nên chữ số này là $3$.

Để giảm bớt các phép tính dư thừa, chúng ta lấy trước độ dài $l_a$ của số bị chia và độ dài $l_b$ của số chia, bắt đầu từ chỉ số $l_a - l_b$, tính thương từ hàng cao đến hàng thấp. Điều này giống với cách làm khi tính bằng tay là căn chữ số cao nhất của lần nhân đầu tiên thẳng hàng với chữ số cao nhất của số bị chia.

Chương trình tham khảo cài đặt một hàm `greater_eq()` dùng để kiểm tra xem số bị chia lấy chỉ số `last_dg` làm hàng thấp nhất có thể trừ tiếp cho số chia mà vẫn giữ không âm hay không. Sau đó với mỗi chữ số của thương, liên tục gọi `greater_eq()`, và khi điều kiện thỏa mãn thì dùng phép trừ số lớn để trừ số chia khỏi số dư, tức là mô phỏng quá trình chia đặt tính.

```cpp
// Kiểm tra xem số bị chia a lấy chỉ số last_dg làm hàng thấp nhất có thể trừ
// tiếp cho số chia b mà vẫn không âm hay không len là độ dài của số chia b,
// tránh phải tính lại nhiều lần
bool greater_eq(int a[], int b[], int last_dg, int len) {
  // Có khả năng phần còn lại của số bị chia dài hơn số chia, trong trường hợp
  // này dài hơn tối đa 1 chữ số, nên chỉ cần kiểm tra như vậy
  if (a[last_dg + len] != 0) return true;
  // So sánh từng chữ số từ hàng cao đến hàng thấp
  for (int i = len - 1; i >= 0; --i) {
    if (a[last_dg + i] > b[i]) return true;
    if (a[last_dg + i] < b[i]) return false;
  }
  // Trường hợp bằng nhau cũng thực hiện được
  return true;
}

void div(int a[], int b[], int c[], int d[]) {
  clear(c);
  clear(d);

  int la, lb;
  for (la = LEN - 1; la > 0; --la)
    if (a[la - 1] != 0) break;
  for (lb = LEN - 1; lb > 0; --lb)
    if (b[lb - 1] != 0) break;
  if (lb == 0) {  // Số chia không thể bằng 0
    puts("> <");
    return;
  }

  // c là thương
  // d là phần còn lại của số bị chia, sau khi thuật toán kết thúc tự nhiên trở
  // thành số dư
  for (int i = 0; i < la; ++i) d[i] = a[i];
  for (int i = la - lb; i >= 0; --i) {
    // Tính chữ số thứ i của thương
    while (greater_eq(d, b, i, lb)) {
      // Nếu trừ được thì trừ
      // Đoạn này là một phép trừ số lớn
      for (int j = 0; j < lb; ++j) {
        d[i + j] -= b[j];
        if (d[i + j] < 0) {
          d[i + j + 1] -= 1;
          d[i + j] += 10;
        }
      }
      // Tăng chữ số này của thương thêm 1
      c[i] += 1;
      // Quay lại đầu vòng lặp, kiểm tra lại
    }
  }
}
```

## Hoàn thành phần nhập môn!

Kết hợp cài đặt của bốn phép toán cơ bản đã giới thiệu ở trên, ta có thể hoàn thành chương trình máy tính được nhắc đến ở đầu bài.

??? note "`calculator.cpp`"
    ```cpp
    #include <cstdio>
    #include <cstring>
    
    constexpr int LEN = 1004;
    
    int a[LEN], b[LEN], c[LEN], d[LEN];
    
    void clear(int a[]) {
      for (int i = 0; i < LEN; ++i) a[i] = 0;
    }
    
    void read(int a[]) {
      static char s[LEN + 1];
      scanf("%s", s);
    
      clear(a);
    
      int len = strlen(s);
      for (int i = 0; i < len; ++i) a[len - i - 1] = s[i] - '0';
    }
    
    void print(int a[]) {
      int i;
      for (i = LEN - 1; i >= 1; --i)
        if (a[i] != 0) break;
      for (; i >= 0; --i) putchar(a[i] + '0');
      putchar('\n');
    }
    
    void add(int a[], int b[], int c[]) {
      clear(c);
    
      for (int i = 0; i < LEN - 1; ++i) {
        c[i] += a[i] + b[i];
        if (c[i] >= 10) {
          c[i + 1] += 1;
          c[i] -= 10;
        }
      }
    }
    
    void sub(int a[], int b[], int c[]) {
      clear(c);
    
      for (int i = 0; i < LEN - 1; ++i) {
        c[i] += a[i] - b[i];
        if (c[i] < 0) {
          c[i + 1] -= 1;
          c[i] += 10;
        }
      }
    }
    
    void mul(int a[], int b[], int c[]) {
      clear(c);
    
      for (int i = 0; i < LEN - 1; ++i) {
        for (int j = 0; j <= i; ++j) c[i] += a[j] * b[i - j];
    
        if (c[i] >= 10) {
          c[i + 1] += c[i] / 10;
          c[i] %= 10;
        }
      }
    }
    
    bool greater_eq(int a[], int b[], int last_dg, int len) {
      if (a[last_dg + len] != 0) return true;
      for (int i = len - 1; i >= 0; --i) {
        if (a[last_dg + i] > b[i]) return true;
        if (a[last_dg + i] < b[i]) return false;
      }
      return true;
    }
    
    void div(int a[], int b[], int c[], int d[]) {
      clear(c);
      clear(d);
    
      int la, lb;
      for (la = LEN - 1; la > 0; --la)
        if (a[la - 1] != 0) break;
      for (lb = LEN - 1; lb > 0; --lb)
        if (b[lb - 1] != 0) break;
      if (lb == 0) {
        puts("> <");
        return;
      }
    
      for (int i = 0; i < la; ++i) d[i] = a[i];
      for (int i = la - lb; i >= 0; --i) {
        while (greater_eq(d, b, i, lb)) {
          for (int j = 0; j < lb; ++j) {
            d[i + j] -= b[j];
            if (d[i + j] < 0) {
              d[i + j + 1] -= 1;
              d[i + j] += 10;
            }
          }
          c[i] += 1;
        }
      }
    }
    
    int main() {
      read(a);
    
      char op[4];
      scanf("%s", op);
    
      read(b);
    
      switch (op[0]) {
        case '+':
          add(a, b, c);
          print(c);
          break;
        case '-':
          sub(a, b, c);
          print(c);
          break;
        case '*':
          mul(a, b, c);
          print(c);
          break;
        case '/':
          div(a, b, c, d);
          print(c);
          print(d);
          break;
        default:
          puts("> <");
      }
    
      return 0;
    }
    ```

## Số lớn nén chữ số

### Giới thiệu

Các phép cộng, trừ, nhân số lớn thông thường đều tách các số tham gia phép toán thành từng chữ số, rồi tính toán theo từng chữ số một.

Ví dụ khi tính $8192 \times 42$, nếu làm theo cách tính số lớn nhân số lớn, thực chất chúng ta đang tính $(8000+100+90+2)\times(40+2)$.

Khi số chữ số nhiều, số lượng các số được tách ra cũng nhiều lên, hiệu suất tính toán số lớn sẽ giảm xuống.

Có cách nào để tối ưu hóa một chút không?

Cách tách số không ảnh hưởng đến kết quả cuối cùng, do đó có thể gộp nhiều chữ số lại với nhau.

### Quá trình

Trong ví dụ trên, cứ mỗi hai chữ số tách thành một số, thì có thể tách thành $(8100+92)\times 42$.

Cách tách như vậy không ảnh hưởng đến kết quả cuối cùng, nhưng vì số lượng các số được tách ra ít đi, hiệu suất tính toán cũng theo đó mà tăng lên.

Hiểu quá trình này dưới góc độ [Hệ đếm](./numeral-sys/base.md), chúng ta sử dụng một hệ cơ số lớn hơn (ở trên cứ mỗi hai chữ số tách thành một số, tương đương với việc tính toán trong hệ cơ số $100$), làm giảm số lượng chữ số tham gia phép toán, nâng cao hiệu suất tính toán.

Đây chính là tư tưởng của **số lớn nén chữ số** (压位高精度).

Dưới đây chúng ta đưa ra mã nguồn phép cộng số lớn nén chữ số, dùng để làm rõ hơn phương pháp cài đặt của nó:

??? note "Cài đặt tham khảo phép cộng số lớn nén chữ số"
    ```cpp
    // Các mảng a, b, c ở đây đều là các số trong hệ cơ số p
    // Khi xuất đáp án cuối cùng cần chuyển số về hệ thập phân
    void add(int a[], int b[], int c[]) {
      clear(c);
    
      for (int i = 0; i < LEN - 1; ++i) {
        c[i] += a[i] + b[i];
        if (c[i] >= p) {  // Trong phép toán số lớn thông thường, p=10
          c[i + 1] += 1;
          c[i] -= p;
        }
      }
    }
    ```

### Phép chia đặt tính hiệu quả với số lớn nén chữ số

Khi sử dụng số lớn nén chữ số, nếu lúc ước lượng thương vẫn dùng phương pháp giới thiệu ở trên, do số lần thử thương sẽ rất nhiều, hằng số tính toán sẽ cực kỳ lớn. Ví dụ trong hệ cơ số $10000$, trung bình mỗi chữ số cần thử thương $5000$ lần, hằng số khổng lồ này là không thể chấp nhận được. Do đó chúng ta cần một cách thử thương hiệu quả hơn.

Chúng ta có thể lấy `double` làm trung gian. Giả sử số bị chia có 4 chữ số là $a_4, a_3, a_2, a_1$, số chia có 3 chữ số là $b_3, b_2, b_1$, vậy thì ta chỉ cần thử thương cho một chữ số: sử dụng hệ cơ số $base$, dùng công thức $\dfrac{a_4 base + a_3}{b_3 + b_2 base^{-1} + (b_1+1)base^{-2}}$ để ước lượng thương. Việc ước lượng thương nhiều chữ số chỉ cần lặp lại quá trình trên. Do số chia tham gia ước lượng thương với độ chính xác 3 chữ số, có thể đảm bảo mối quan hệ giữa thương ước lượng $q'$ và thương thực tế $q$ thỏa mãn $q - 1 \le q' \le q$, như vậy mỗi chữ số chỉ cần tối đa hai lần thử thương. Đồng thời yêu cầu $base^3$ nằm trong độ chính xác hiệu dụng của `double`, tức $base^3 < 2^{53}$, vì vậy khi vận dụng phương pháp này kiến nghị không vượt quá hệ cơ số $32768$, nếu không rất dễ phát sinh sai số do không đủ độ chính xác dẫn đến kết quả sai.

Ngoài ra, do thương ước lượng luôn nhỏ hơn hoặc bằng thương thực tế, nên vẫn còn không gian để tối ưu thêm nữa. Trong đại đa số trường hợp mỗi chữ số chỉ ước lượng thương một lần, như vậy khi ước lượng thương ở chữ số tiếp theo, tuy thương thu được có thể lớn hơn hoặc bằng $base$ do sai số từ chữ số trước gây ra, nhưng điều này không sao cả, chỉ cần thực hiện nhớ đồng loạt ở bước cuối cùng là được. Lấy một ví dụ, giả sử $base$ là 10, tính $395081 / 9876$, các bước tính thử thương như sau:

1.  Đầu tiên tính thử thương được $3950 / 988 = 3$, suy ra $395081 - (9876 \times 3 \times 10^1) = 98801$, bước này xuất hiện sai số, nhưng không cần bận tâm, tiếp tục bước tính tiếp theo.
2.  Đối với số dư $98801$ tiếp tục tính thử thương được $9880 / 988 = 10$, suy ra $98801 - (9876 \times 10 \times 10^0) = 41$, đây chính là số dư cuối cùng.
3.  Cộng các kết quả của quá trình thử thương lại và xử lý nhớ, tức là $3 \times 10^1 + 10 \times 10^0 = 40$ chính là thương chính xác.

Phương pháp tuy nhìn có vẻ đơn giản, nhưng khi cài đặt cụ thể rất dễ gặp bẫy, vì vậy dưới đây cung cấp một cài đặt đã qua nhiều lần kiểm chứng xác nhận không có lỗi để mọi người tham khảo, các chi tiết cần lưu ý cũng được viết trong phần chú thích.

??? note "Cài đặt tham khảo phép chia đặt tính hiệu quả với số lớn nén chữ số"
    ```cpp
    // Template và cài đặt đầy đủ
    // https://baobaobear.github.io/post/20210228-bigint1/ Trừ đi kết quả của b nhân
    // với mul rồi dịch trái offset vị trí, phục vụ cho phép chia
    BigIntSimple &sub_mul(const BigIntSimple &b, int mul, int offset) {
      if (mul == 0) return *this;
      int borrow = 0;
      // Khác với phép trừ, borrow có thể rất lớn, không thể dùng cách viết của phép
      // trừ
      for (size_t i = 0; i < b.v.size(); ++i) {
        borrow += v[i + offset] - b.v[i] * mul - BIGINT_BASE + 1;
        v[i + offset] = borrow % BIGINT_BASE + BIGINT_BASE - 1;
        borrow /= BIGINT_BASE;
      }
      // Nếu vẫn còn mượn thì tiếp tục xử lý
      for (size_t i = b.v.size(); borrow; ++i) {
        borrow += v[i + offset] - BIGINT_BASE + 1;
        v[i + offset] = borrow % BIGINT_BASE + BIGINT_BASE - 1;
        borrow /= BIGINT_BASE;
      }
      return *this;
    }
    
    BigIntSimple div_mod(const BigIntSimple &b, BigIntSimple &r) const {
      BigIntSimple d;
      r = *this;
      if (absless(b)) return d;
      d.v.resize(v.size() - b.v.size() + 1);
      // Tính trước nghịch đảo của 3 chữ số cao nhất của số chia + 1, nếu 3 chữ số
      // cao nhất là a3, a2, a1 Thì db là nghịch đảo của a3 + a2/base +
      // (a1+1)/base^2, cuối cùng dùng phép nhân để ước lượng từng chữ số của thương
      // Cách này khi BIGINT_BASE <= 32768 có thể dùng trong phạm vi int32
      // Nhưng ngay cả khi dùng int64, cũng chỉ dùng được khi BIGINT_BASE <= 131072
      // (do giới hạn độ chính xác của double) Có thể đảm bảo mối quan hệ giữa kết
      // quả ước lượng q' và kết quả thực tế q thỏa mãn q' <= q <= q' + 1 Do đó việc
      // thử thương mỗi chữ số trung bình chỉ cần một lần, chỉ cần xử lý nhớ đồng
      // loạt ở phía sau là được Nếu muốn sử dụng base lớn hơn, thì cần đổi sang
      // phương án thử thương khác
      double t = (b.get((unsigned)b.v.size() - 2) +
                  (b.get((unsigned)b.v.size() - 3) + 1.0) / BIGINT_BASE);
      double db = 1.0 / (b.v.back() + t / BIGINT_BASE);
      for (size_t i = v.size() - 1, j = d.v.size() - 1; j <= v.size();) {
        int rm = r.get(i + 1) * BIGINT_BASE + r.get(i);
        int m = std::max((int)(db * rm), r.get(i + 1));
        r.sub_mul(b, m, j);
        d.v[j] += m;
        if (!r.get(i + 1))  // Kiểm tra xem chữ số cao nhất đã bằng 0 chưa, tránh
                            // trường hợp cực đoan
          --i, --j;
      }
      r.trim();
      // Hiệu chỉnh hàng đơn vị của kết quả
      int carry = 0;
      while (!r.absless(b)) {
        r.subtract(b);
        ++carry;
      }
      // Hiệu chỉnh nhớ cho từng chữ số
      for (size_t i = 0; i < d.v.size(); ++i) {
        carry += d.v[i];
        d.v[i] = carry % BIGINT_BASE;
        carry /= BIGINT_BASE;
      }
      d.trim();
      d.sign = sign * b.sign;
      return d;
    }
    
    BigIntSimple operator/(const BigIntSimple &b) const {
      BigIntSimple r;
      return div_mod(b, r);
    }
    
    BigIntSimple operator%(const BigIntSimple &b) const {
      BigIntSimple r;
      div_mod(b, r);
      return r;
    }
    ```

## Phép nhân Karatsuba

Ký hiệu số chữ số của số lớn là $n$, khi đó phép nhân đặt tính độ chính xác cao — độ chính xác cao cần tiêu tốn thời gian $O(n^2)$. Mục này giới thiệu một thuật toán có độ phức tạp thời gian tối ưu hơn, được đề xuất bởi nhà toán học Liên Xô (Nga) Anatoly Karatsuba, là một thuật toán Chia để trị.

Xét hai số nguyên lớn thập phân $x$ và $y$, đều gồm $n$ chữ số (có thể có chữ số 0 đứng đầu). Lấy tùy ý $0 < m < n$, ký hiệu

$$
\begin{aligned}
x &= x_1 \cdot 10^m + x_0, \\
y &= y_1 \cdot 10^m + y_0, \\
x \cdot y &= z_2 \cdot 10^{2m} + z_1 \cdot 10^m + z_0,
\end{aligned}
$$

trong đó $x_0, y_0, z_0, z_1 < 10^m$. Ta có

$$
\begin{aligned}
z_2 &= x_1 \cdot y_1, \\
z_1 &= x_1 \cdot y_0 + x_0 \cdot y_1, \\
z_0 &= x_0 \cdot y_0.
\end{aligned}
$$

Quan sát thấy

$$
z_1 = (x_1 + x_0) \cdot (y_1 + y_0) - z_2 - z_0,
$$

như vậy để tính $z_1$, chỉ cần tính $(x_1 + x_0) \cdot (y_1 + y_0)$, rồi trừ đi $z_0$ và $z_2$ là được.

Biểu thức trên thực chất là cốt lõi của thuật toán Karatsuba, nó biến đổi bài toán nhân có độ dài $n$ thành $3$ bài toán con có độ dài nhỏ hơn. Nếu đặt $m = \left\lceil \dfrac n 2 \right\rceil$, ký hiệu thời gian thuật toán Karatsuba tính phép nhân hai số nguyên $n$ chữ số là $T(n)$, thì ta có $T(n) = 3 \cdot T \left(\left\lceil \dfrac n 2 \right\rceil\right) + O(n)$, theo định lý thợ (Master Theorem) thu được $T(n) = \Theta(n^{\log_2 3}) \approx \Theta(n^{1.585})$.

Toàn bộ quá trình có thể cài đặt bằng đệ quy. Để rõ ràng hơn, đoạn code dưới đây cài đặt phép nhân đa thức thông qua thuật toán Karatsuba, cuối cùng mới xử lý toàn bộ vấn đề nhớ.

??? note "karatsuba_mulc.cpp"
    ```cpp
    int *karatsuba_polymul(int n, int *a, int *b) {
      if (n <= 32) {
        // Khi quy mô nhỏ thì tính trực tiếp, tránh tổn thất hiệu năng do tiếp tục
        // đệ quy mang lại
        int *r = new int[n * 2 + 1]();
        for (int i = 0; i <= n; ++i)
          for (int j = 0; j <= n; ++j) r[i + j] += a[i] * b[j];
        return r;
      }
    
      int m = n / 2 + 1;
      int *r = new int[m * 4 + 1]();
      int *z0, *z1, *z2;
    
      z0 = karatsuba_polymul(m - 1, a, b);
      z2 = karatsuba_polymul(n - m, a + m, b + m);
    
      // Tính z1
      // Thay đổi tạm thời, sau khi tính xong thì khôi phục lại
      for (int i = 0; i + m <= n; ++i) a[i] += a[i + m];
      for (int i = 0; i + m <= n; ++i) b[i] += b[i + m];
      z1 = karatsuba_polymul(m - 1, a, b);
      for (int i = 0; i + m <= n; ++i) a[i] -= a[i + m];
      for (int i = 0; i + m <= n; ++i) b[i] -= b[i + m];
      for (int i = 0; i <= (m - 1) * 2; ++i) z1[i] -= z0[i];
      for (int i = 0; i <= (n - m) * 2; ++i) z1[i] -= z2[i];
    
      // Kết hợp từ z0, z1, z2 để thu được kết quả
      for (int i = 0; i <= (m - 1) * 2; ++i) r[i] += z0[i];
      for (int i = 0; i <= (m - 1) * 2; ++i) r[i + m] += z1[i];
      for (int i = 0; i <= (n - m) * 2; ++i) r[i + m * 2] += z2[i];
    
      delete[] z0;
      delete[] z1;
      delete[] z2;
      return r;
    }
    
    void karatsuba_mul(int a[], int b[], int c[]) {
      int *r = karatsuba_polymul(LEN - 1, a, b);
      memcpy(c, r, sizeof(int) * LEN);
      for (int i = 0; i < LEN - 1; ++i)
        if (c[i] >= 10) {
          c[i + 1] += c[i] / 10;
          c[i] %= 10;
        }
      delete[] r;
    }
    ```

??? note "Về `new` và `delete`"
    Xem [Memory Pool](../contest/common-tricks.md#memory-pool-bể-bộ-nhớ).

Tuy nhiên cách cài đặt như vậy tồn tại một vấn đề: trong hệ cơ số $b$, mỗi hệ số của đa thức đều có thể đạt tới bậc $n \cdot b^2$, trong cài đặt số lớn nén chữ số có thể gây tràn số nguyên (integer overflow); còn nếu xử lý nhớ ngay trong phép nhân đa thức, thì kết quả của $x_1 + x_0$ và $y_1 + y_0$ có thể đạt tới $2 \cdot b^m$, làm tăng thêm một chữ số (nếu dùng cách tính $x_1 - x_0$, thì bắt buộc phải xử lý đặc biệt trường hợp số âm). Do đó, cần lựa chọn cách cài đặt tùy theo tình huống ứng dụng thực tế.

## Phép nhân số nguyên lớn hiệu quả dựa trên đa thức

Nếu quy mô dữ liệu đạt tới $10^{10^5}$ hoặc lớn hơn, phép nhân số lớn thông thường có thể bị quá thời gian (TLE). Mục này sẽ giới thiệu phương pháp dùng đa thức để tối ưu hóa loại phép nhân này.

Đối với một số nguyên thập phân $n$ chữ số $a$, có thể coi nó như một đa thức có mỗi hệ số đều là số nguyên và nhỏ hơn $10$: $A = a_0 10^0 + a_1 10^1 + \cdots + a_{n-1} 10^{n-1}$. Như vậy, chúng ta đã chuyển đổi phép nhân hai số nguyên thành phép nhân hai đa thức.

Độ phức tạp thời gian của phép nhân đa thức thông thường vẫn là $O(n^2)$, nhưng có thể tối ưu hóa bằng các thuật toán trong phần đa thức như [Biến đổi Fourier nhanh (FFT)](poly/fft.md), [Biến đổi số học nhanh (NTT)](poly/ntt.md), độ phức tạp thời gian sau khi tối ưu là $O(n \log n)$.

## Lớp đóng gói (Wrapper Class)

[Ở đây](https://paste.ubuntu.com/p/7VKYzpC7dn/) có một lớp số nguyên lớn đã được đóng gói sẵn, và [ở đây](https://github.com/Baobaobear/MiniBigInteger/blob/main/bigint_tiny.h) có một lớp cài đặt siêu nhỏ gọn hỗ trợ độ dài động và bốn phép toán cơ bản.

??? note "Đây là một template khác"
    ```cpp
    constexpr int MAXN = 9999;
    // MAXN là số lớn nhất trong một chữ số (một phần tử)
    constexpr int MAXSIZE = 10024;
    // MAXSIZE là số lượng chữ số (phần tử)
    constexpr int DLEN = 4;
    
    // DLEN ghi lại số chữ số được nén
    struct Big {
      int a[MAXSIZE], len;
      bool flag;  // Đánh dấu dấu '-'
    
      Big() {
        len = 1;
        memset(a, 0, sizeof a);
        flag = false;
      }
    
      Big(const int);
      Big(const char*);
      Big(const Big&);
      Big& operator=(const Big&);
      Big operator+(const Big&) const;
      Big operator-(const Big&) const;
      Big operator*(const Big&) const;
      Big operator/(const int&) const;
      // TODO: Big / Big;
      Big operator^(const int&) const;
      // TODO: Big ^ Big;
    
      // TODO: Phép toán bit cho Big;
    
      int operator%(const int&) const;
      // TODO: Big ^ Big;
      bool operator<(const Big&) const;
      bool operator<(const int& t) const;
      void print() const;
    };
    
    Big::Big(const int b) {
      int c, d = b;
      len = 0;
      memset(a, 0, sizeof a);
      while (d > MAXN) {
        c = d - (d / (MAXN + 1) * (MAXN + 1));
        d = d / (MAXN + 1);
        a[len++] = c;
      }
      a[len++] = d;
    }
    
    Big::Big(const char* s) {
      int t, k, index, l;
      memset(a, 0, sizeof a);
      l = strlen(s);
      len = l / DLEN;
      if (l % DLEN) ++len;
      index = 0;
      for (int i = l - 1; i >= 0; i -= DLEN) {
        t = 0;
        k = i - DLEN + 1;
        if (k < 0) k = 0;
        for (int j = k; j <= i; ++j) t = t * 10 + s[j] - '0';
        a[index++] = t;
      }
    }
    
    Big::Big(const Big& T) : len(T.len) {
      memset(a, 0, sizeof a);
      for (int i = 0; i < len; ++i) a[i] = T.a[i];
      // TODO: Nạp chồng chỗ này?
    }
    
    Big& Big::operator=(const Big& T) {
      memset(a, 0, sizeof a);
      len = T.len;
      for (int i = 0; i < len; ++i) a[i] = T.a[i];
      return *this;
    }
    
    Big Big::operator+(const Big& T) const {
      Big t(*this);
      int big = len;
      if (T.len > len) big = T.len;
      for (int i = 0; i < big; ++i) {
        t.a[i] += T.a[i];
        if (t.a[i] > MAXN) {
          ++t.a[i + 1];
          t.a[i] -= MAXN + 1;
        }
      }
      if (t.a[big])
        t.len = big + 1;
      else
        t.len = big;
      return t;
    }
    
    Big Big::operator-(const Big& T) const {
      int big;
      bool ctf;
      Big t1, t2;
      if (*this < T) {
        t1 = T;
        t2 = *this;
        ctf = true;
      } else {
        t1 = *this;
        t2 = T;
        ctf = false;
      }
      big = t1.len;
      int j = 0;
      for (int i = 0; i < big; ++i) {
        if (t1.a[i] < t2.a[i]) {
          j = i + 1;
          while (t1.a[j] == 0) ++j;
          --t1.a[j--];
          // WTF?
          while (j > i) t1.a[j--] += MAXN;
          t1.a[i] += MAXN + 1 - t2.a[i];
        } else
          t1.a[i] -= t2.a[i];
      }
      t1.len = big;
      while (t1.len > 1 && t1.a[t1.len - 1] == 0) {
        --t1.len;
        --big;
      }
      if (ctf) t1.a[big - 1] = -t1.a[big - 1];
      return t1;
    }
    
    Big Big::operator*(const Big& T) const {
      Big res;
      int up;
      int te, tee;
      for (int i = 0; i < len; ++i) {
        up = 0;
        for (int j = 0; j < T.len; ++j) {
          te = a[i] * T.a[j] + res.a[i + j] + up;
          if (te > MAXN) {
            tee = te - te / (MAXN + 1) * (MAXN + 1);
            up = te / (MAXN + 1);
            res.a[i + j] = tee;
          } else {
            up = 0;
            res.a[i + j] = te;
          }
        }
        if (up) res.a[i + T.len] = up;
      }
      res.len = len + T.len;
      while (res.len > 1 && res.a[res.len - 1] == 0) --res.len;
      return res;
    }
    
    Big Big::operator/(const int& b) const {
      Big res;
      // Số dư sau khi nhân với MAXN + 1 có thể vượt quá phạm vi của int, cần sử
      // dụng long long
      long long down = 0;
      for (int i = len - 1; i >= 0; --i) {
        long long cur = a[i] + down * (MAXN + 1);
        res.a[i] = cur / b;
        down = cur % b;
      }
      res.len = len;
      while (res.len > 1 && res.a[res.len - 1] == 0) --res.len;
      return res;
    }
    
    int Big::operator%(const int& b) const {
      // Số dư sau khi nhân với MAXN + 1 có thể vượt quá phạm vi của int, cần sử
      // dụng long long
      long long d = 0;
      for (int i = len - 1; i >= 0; --i) d = (d * (MAXN + 1) + a[i]) % b;
      return d;
    }
    
    Big Big::operator^(const int& n) const {
      Big t(*this), res(1);
      int y = n;
      while (y) {
        if (y & 1) res = res * t;
        t = t * t;
        y >>= 1;
      }
      return res;
    }
    
    bool Big::operator<(const Big& T) const {
      int ln;
      if (len < T.len) return true;
      if (len == T.len) {
        ln = len - 1;
        while (ln >= 0 && a[ln] == T.a[ln]) --ln;
        if (ln >= 0 && a[ln] < T.a[ln]) return true;
        return false;
      }
      return false;
    }
    
    bool Big::operator<(const int& t) const {
      Big tee(t);
      return *this < tee;
    }
    
    void Big::print() const {
      printf("%d", a[len - 1]);
      for (int i = len - 2; i >= 0; --i) printf("%04d", a[i]);
    }
    
    void print(const Big& s) {
      int len = s.len;
      printf("%d", s.a[len - 1]);
      for (int i = len - 2; i >= 0; --i) printf("%04d", s.a[i]);
    }
    
    char s[100024];
    ```

## Bài tập

-   [NOIP 2012 Trò chơi của Quốc vương](https://loj.ac/problem/2603)
-   [SPOJ - Fast Multiplication](http://www.spoj.com/problems/MUL/en/)
-   [SPOJ - GCD2](http://www.spoj.com/problems/GCD2/)
-   [UVa - Division](https://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=1024)
-   [UVa - Fibonacci Freeze](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=436)
-   [Codeforces - Notepad](http://codeforces.com/contest/17/problem/D)

## Tài liệu tham khảo và liên kết

1.  [Karatsuba algorithm - Wikipedia](https://en.wikipedia.org/wiki/Karatsuba_algorithm)
