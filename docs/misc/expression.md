author: Ir1d, Anguei, hsfzLZH1, siger-young, HeRaNO, c8ef

Bài toán tính giá trị biểu thức thường yêu cầu đầu vào là một string biểu diễn biểu thức và xuất ra giá trị của nó. Tất nhiên cũng có các biến thể như: biểu thức có chứa dấu ngoặc hay không, phép toán lũy thừa, chứa bao nhiêu biến, kiểm tra xem nhiều biểu thức có tương đương nhau hay không, v.v.

Biểu thức thường cần được phân tích cú pháp (grammar parsing) trước rồi mới tính giá trị, hoặc có thể vừa phân tích vừa tính giá trị. Phân tích cú pháp dùng để kiểm tra xem string đầu vào có phải là biểu thức hợp lệ hay không, thường sử dụng bộ phân tích cú pháp (parser).

Biểu thức bao gồm hai loại ký tự: toán hạng và toán tử. Đối với một biểu thức có độ dài $n$, nhờ phương pháp phân tích phù hợp, ta có thể hoàn thành việc phân tích và tính giá trị trong độ phức tạp thời gian $O(n)$.

## Cây biểu thức và ký pháp nghịch đảo Ba Lan

Một phương pháp đệ quy để phân tích biểu thức là xem biểu thức như các quy tắc ngữ pháp thông thường để phân tích, sau khi phân tích sẽ tách thành cây biểu thức như hình minh họa, rồi tính toán từ dưới lên trên cây.

![](./images/bet.svg)

Thực hiện [Duyệt cây](../graph/tree-basic.md#duyệt-cây) trên cây biểu thức có thể thu được các loại biểu thức khác nhau. Biểu thức số học được chia thành ba loại: biểu thức tiền tố, biểu thức trung tố và biểu thức hậu tố. Biểu thức trung tố là dạng biểu thức thường dùng nhất trong đời sống hằng ngày; biểu thức hậu tố là dạng biểu thức mà máy tính dễ hiểu.

-   Duyệt tiền tự tương ứng với biểu thức tiền tố (ký pháp Ba Lan)
-   Duyệt trung tự tương ứng với biểu thức trung tố
-   Duyệt hậu tự tương ứng với biểu thức hậu tố (ký pháp nghịch đảo Ba Lan)

Ký pháp nghịch đảo Ba Lan (biểu thức hậu tố) là một hình thức viết biểu thức toán học, trong đó toán tử nằm sau các toán hạng của nó. Ví dụ, biểu thức sau:

$$
a+b*c*d+(e-f)*(g*h+i)
$$

Có thể được viết bằng ký pháp nghịch đảo Ba Lan là:

$$
abc*d*+ef-gh*i+*+
$$

Do đó, ký pháp nghịch đảo Ba Lan tương ứng 1-1 với cây biểu thức. Ký pháp nghịch đảo Ba Lan không cần dùng dấu ngoặc để biểu diễn, thứ tự thực hiện phép toán của nó được xác định duy nhất.

Ký pháp nghịch đảo Ba Lan thuận tiện cho việc tính toán trong thời gian tuyến tính. Ví dụ: trong biểu thức nghịch đảo Ba Lan $3~2~*~1~-$, trước tiên tính $3 \times 2 = 6$ (sử dụng toán tử đầu tiên), sau đó tính $6 - 1 = 5$. Để tính biểu thức nghịch đảo Ba Lan, chỉ cần **duy trì một ngăn xếp chứa số; mỗi khi gặp một toán tử, lấy hai phần tử ở đỉnh ngăn xếp ra, rồi đẩy kết quả phép toán trở lại vào ngăn xếp**. Cuối cùng, phần tử duy nhất còn lại trong ngăn xếp chính là kết quả của biểu thức nghịch đảo Ba Lan đó. Độ phức tạp thời gian của thuật toán này là $O(n)$.

Việc phân tích biểu thức bằng phương pháp đệ quy có thành công hay không phụ thuộc vào việc thiết kế quy tắc ngữ pháp có hợp lý hay không, tức là có thể thu được cây biểu thức mong muốn một cách thành công hay không. Ví dụ:

$$
a+b*c
$$

Tùy theo độ ưu tiên khác nhau giữa dấu cộng và dấu nhân, biểu thức trung tố này có thể chuyển đổi thành hai cây biểu thức khác nhau. Có thể thấy, việc thiết kế quy tắc ngữ pháp phụ thuộc rất nhiều vào độ ưu tiên của toán tử. Thiết kế các quy tắc ngữ pháp đệ quy tương ứng dựa trên độ ưu tiên của toán tử trên thực tế là một việc không hề dễ dàng.

Phương pháp được giới thiệu dưới đây xem toán tử và độ ưu tiên của nó như một thể thống nhất, sử dụng phương pháp không đệ quy, trực tiếp dựa vào độ ưu tiên của toán tử để phân tích và tính toán biểu thức.

## Biểu thức có ngoặc chỉ chứa toán tử hai ngôi kết hợp trái

Xét bài toán đơn giản hóa. Giả sử tất cả toán tử đều là toán tử hai ngôi: mọi toán tử đều có hai tham số. Đồng thời tất cả toán tử đều kết hợp trái: nếu độ ưu tiên của các toán tử bằng nhau thì thực hiện từ trái sang phải. Cho phép sử dụng dấu ngoặc.

Loại biểu thức trung tố này có thể chuyển sang biểu thức hậu tố rồi tính toán. Dùng hai [Ngăn xếp (Stack)](../ds/stack.md) để lần lượt lưu toán tử và toán hạng; mỗi khi gặp một số thì đưa thẳng vào ngăn xếp toán hạng. Mỗi khối toán tử tương ứng với một cặp dấu ngoặc. Khi gặp toán tử mới, lần lượt lấy ra các toán tử trong khối ở đỉnh ngăn xếp có độ ưu tiên lớn hơn hoặc bằng nó và tính biểu thức con tương ứng, sau đó đẩy toán tử mới vào ngăn xếp. Bằng cách này, các toán tử trong mỗi khối được sắp xếp theo thứ tự độ ưu tiên giảm dần từ đỉnh ngăn xếp xuống đáy ngăn xếp.

Phần dưới đây dùng từ «xuất» để chỉ việc xuất ra biểu thức hậu tố, tức là đặt số đó lên ngăn xếp toán hạng, hoặc lấy toán tử và hai toán hạng ra, tính toán rồi đẩy kết quả trở lại ngăn xếp toán hạng. Quét biểu thức trung tố này từ trái sang phải:

1.  Nếu gặp số, xuất thẳng số đó.
2.  Nếu gặp dấu ngoặc mở, đặt nó lên ngăn xếp toán tử.
3.  Nếu gặp dấu ngoặc đóng, liên tục xuất phần tử ở đỉnh ngăn xếp cho đến khi gặp dấu ngoặc mở, rồi lấy dấu ngoặc mở ra khỏi ngăn xếp. Nói cách khác, thực hiện toàn bộ các toán tử bên trong một cặp dấu ngoặc.
4.  Nếu gặp toán tử khác, liên tục xuất toàn bộ các toán tử có độ ưu tiên lớn hơn hoặc bằng toán tử hiện tại. Cuối cùng, đưa toán tử mới vào ngăn xếp toán tử.
5.  Sau khi xử lý xong toàn bộ string, một số toán tử có thể vẫn còn trong ngăn xếp, vì vậy lần lượt xuất các ký hiệu còn lại trong ngăn xếp, quá trình chuyển đổi biểu thức kết thúc.

Dưới đây là cài đặt của phương pháp này cho bốn toán tử $+$, $-$, $*$, $/$:

??? note "Mã mẫu"
    ```cpp
    
    bool delim(char c) { return c == ' '; }
    
    bool is_op(char c) { return c == '+' || c == '-' || c == '*' || c == '/'; }
    
    int priority(char op) {
      if (op == '+' || op == '-') return 1;
      if (op == '*' || op == '/') return 2;
      return -1;
    }
    
    void process_op(stack<int>& st,
                    char op) {  // Cũng có thể dùng để tính biểu thức hậu tố
      int r = st.top();  // Lấy phần tử ở đỉnh ngăn xếp, chú ý thứ tự
      st.pop();
      int l = st.top();
      st.pop();
      switch (op) {
        case '+':
          st.push(l + r);
          break;
        case '-':
          st.push(l - r);
          break;
        case '*':
          st.push(l * r);
          break;
        case '/':
          st.push(l / r);
          break;
      }
    }
    
    int evaluate(string& s) {  // Cũng có thể sửa đổi để chuyển biểu thức trung tố
                               // sang biểu thức hậu tố
      stack<int> st;
      stack<char> op;
      for (int i = 0; i < (int)s.size(); i++) {
        if (delim(s[i])) continue;
    
        if (s[i] == '(') {
          op.push('(');  // 2. Nếu gặp dấu ngoặc mở, đặt nó lên ngăn xếp toán tử
        } else if (s[i] == ')') {  // 3. Nếu gặp dấu ngoặc đóng, thực hiện toàn bộ
                                   // toán tử trong một cặp ngoặc
          while (op.top() != '(') {
            process_op(st, op.top());
            op.pop();  // Liên tục xuất phần tử đỉnh ngăn xếp cho đến khi gặp dấu
                       // ngoặc mở
          }
          op.pop();                // Lấy dấu ngoặc mở ra khỏi ngăn xếp
        } else if (is_op(s[i])) {  // 4. Nếu gặp toán tử khác
          char cur_op = s[i];
          while (!op.empty() && priority(op.top()) >= priority(cur_op)) {
            process_op(st, op.top());
            op.pop();  // Liên tục xuất toàn bộ toán tử có độ ưu tiên lớn hơn hoặc
                       // bằng toán tử hiện tại
          }
          op.push(cur_op);  // Đưa toán tử mới vào ngăn xếp toán tử
        } else {            // 1. Nếu gặp số, xuất thẳng số đó
          int number = 0;
          while (i < (int)s.size() && isalnum(s[i]))
            number = number * 10 + s[i++] - '0';
          --i;
          st.push(number);
        }
      }
    
      while (!op.empty()) {
        process_op(st, op.top());
        op.pop();
      }
      return st.top();
    }
    
    ```

Thuật toán sử dụng ngầm ký pháp nghịch đảo Ba Lan để tính giá trị biểu thức như trên có độ phức tạp thời gian là $O(n)$. Bằng cách sửa đổi nhẹ cài đặt trên, ta cũng có thể thu được biểu thức nghịch đảo Ba Lan dưới dạng tường minh.

### Toán tử một ngôi và toán tử kết hợp phải

Bây giờ giả sử biểu thức còn chứa toán tử một ngôi, tức là toán tử chỉ có một tham số. Dấu cộng một ngôi và dấu trừ một ngôi là những ví dụ phổ biến của toán tử một ngôi.

Một điểm khác biệt của trường hợp này là cần xác định toán tử hiện tại là toán tử một ngôi hay toán tử hai ngôi.

Nhận thấy rằng trước một toán tử một ngôi thường có một toán tử khác hoặc dấu ngoặc mở, còn nếu toán tử một ngôi nằm ở đầu biểu thức thì không có gì đứng trước nó. Trước một toán tử hai ngôi luôn có một toán hạng hoặc dấu ngoặc đóng. Do đó, ta có thể đánh dấu xem toán tử tiếp theo có thể là toán tử một ngôi hay không.

Ngoài ra, cần thực hiện toán tử một ngôi và toán tử hai ngôi theo cách khác nhau, sao cho độ ưu tiên của toán tử một ngôi cao hơn mọi toán tử hai ngôi. Cần lưu ý rằng một số toán tử một ngôi, chẳng hạn dấu cộng một ngôi và dấu trừ một ngôi, thực chất là kết hợp phải.

Kết hợp phải có nghĩa là mỗi khi độ ưu tiên bằng nhau, phải tính toán các toán tử từ phải sang trái.

Như đã nêu trên, toán tử một ngôi thường là kết hợp phải. Một ví dụ khác của toán tử kết hợp phải là toán tử lũy thừa. Thông thường $a \wedge b \wedge c$ được hiểu là $a^{b^c}$, chứ không phải $(a^b)^c$.

Để xử lý đúng loại toán tử này, thay đổi tương ứng là nếu độ ưu tiên bằng nhau thì sẽ trì hoãn thao tác lấy toán tử ra khỏi ngăn xếp.

Phần mã cần thay đổi như sau. Đổi:

```cpp

while (!op.empty() && priority(op.top()) >= priority(cur_op)) 
```

thành

```cpp

while (!op.empty() &&
       ((left_assoc(cur_op) && priority(op.top()) >= priority(cur_op)) ||
        (!left_assoc(cur_op) && priority(op.top()) > priority(cur_op))))

```

Trong đó `left_assoc` là một hàm quyết định xem toán tử có phải là kết hợp trái hay không.

Đây là cài đặt cho các toán tử hai ngôi $+$, $-$, $*$, $/$ và các toán tử một ngôi $+$ và $-$:

??? note "Mã mẫu"
    ```cpp
    
    bool delim(char c) { return c == ' '; }
    
    bool is_op(char c) { return c == '+' || c == '-' || c == '*' || c == '/'; }
    
    bool is_unary(char c) { return c == '+' || c == '-'; }
    
    int priority(char op) {
      if (op < 0)  // unary operator
        return 3;
      if (op == '+' || op == '-') return 1;
      if (op == '*' || op == '/') return 2;
      return -1;
    }
    
    void process_op(stack<int>& st, char op) {
      if (op < 0) {
        int l = st.top();
        st.pop();
        switch (-op) {
          case '+':
            st.push(l);
            break;
          case '-':
            st.push(-l);
            break;
        }
      } else {  // Lấy phần tử ở đỉnh ngăn xếp, chú ý thứ tự
        int r = st.top();
        st.pop();
        int l = st.top();
        st.pop();
        switch (op) {
          case '+':
            st.push(l + r);
            break;
          case '-':
            st.push(l - r);
            break;
          case '*':
            st.push(l * r);
            break;
          case '/':
            st.push(l / r);
            break;
        }
      }
    }
    
    int evaluate(string& s) {
      stack<int> st;
      stack<char> op;
      bool may_be_unary = true;
      for (int i = 0; i < (int)s.size(); i++) {
        if (delim(s[i])) continue;
    
        if (s[i] == '(') {
          op.push('(');  // 2. Nếu gặp dấu ngoặc mở, đặt nó lên ngăn xếp toán tử
          may_be_unary = true;
        } else if (s[i] == ')') {  // 3. Nếu gặp dấu ngoặc đóng, thực hiện toàn bộ
                                   // toán tử trong một cặp ngoặc
          while (op.top() != '(') {
            process_op(st, op.top());
            op.pop();  // Liên tục xuất phần tử đỉnh ngăn xếp cho đến khi gặp dấu
                       // ngoặc mở
          }
          op.pop();  // Lấy dấu ngoặc mở ra khỏi ngăn xếp
          may_be_unary = false;
        } else if (is_op(s[i])) {  // 4. Nếu gặp toán tử khác
          char cur_op = s[i];
          if (may_be_unary && is_unary(cur_op)) cur_op = -cur_op;
          while (!op.empty() &&
                 ((cur_op >= 0 && priority(op.top()) >= priority(cur_op)) ||
                  (cur_op < 0 && priority(op.top()) > priority(cur_op)))) {
            process_op(st, op.top());
            op.pop();  // Liên tục xuất toàn bộ toán tử có độ ưu tiên lớn hơn hoặc
                       // bằng toán tử hiện tại
          }
          op.push(cur_op);  // Đưa toán tử mới vào ngăn xếp toán tử
          may_be_unary = true;
        } else {  // 1. Nếu gặp số, xuất thẳng số đó
          int number = 0;
          while (i < (int)s.size() && isalnum(s[i]))
            number = number * 10 + s[i++] - '0';
          --i;
          st.push(number);
          may_be_unary = false;
        }
      }
    
      while (!op.empty()) {
        process_op(st, op.top());
        op.pop();
      }
      return st.top();
    }
    
    ```

## Tài liệu tham khảo

**Trang này chủ yếu được dịch từ bài viết [Разбор выражений. Обратная польская нотация](https://e-maxx.ru/algo/expressions_parsing) và bản dịch tiếng Anh của nó [Expression parsing](https://cp-algorithms.com/string/expression_parsing.html). Trong đó, bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0.**

## Đọc thêm

1.  [Operator-precedence\_parser](https://en.wikipedia.org/wiki/Operator-precedence_parser)
2.  [Shunting yard algorithm](https://en.wikipedia.org/wiki/Shunting_yard_algorithm)

## Bài tập

1.  [NOIP2013 普及组 表达式求值](https://www.luogu.com.cn/problem/P1981)
2.  [后缀表达式](https://www.luogu.com.cn/problem/P1449)
3.  [Transform the Expression](https://www.spoj.com/problems/ONP/)
