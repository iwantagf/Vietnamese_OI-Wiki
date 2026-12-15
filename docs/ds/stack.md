## Giới thiệu

![](./images/stack.svg)

Ngăn xếp (Stack) là một cấu trúc dữ liệu tuyến tính thường dùng trong OI. Lưu ý rằng bài viết này chủ yếu nói về cấu trúc dữ liệu ngăn xếp, chứ không phải ngăn xếp hệ thống/không gian ngăn xếp (system stack/stack space) khi chạy chương trình.

Việc chỉnh sửa và truy cập ngăn xếp tuân theo nguyên tắc vào sau ra trước (Last In First Out), do đó ngăn xếp thường được gọi là danh sách vào sau ra trước, viết tắt là LIFO.

??? warning "Warning"
    LIFO biểu thị rằng phần tử vào sau cùng **hiện đang ở trong container** sẽ ra trước tiên.
    
    Xét một ngăn xếp như sau:
    
    ```text
    push(1)
    pop(1)
    push(2)
    pop(2)
    ```
    
    Nếu xét trên tổng thể, 1 vào ngăn xếp trước nhất, ra khỏi ngăn xếp trước nhất, 2 vào ngăn xếp sau cùng, ra khỏi ngăn xếp sau cùng, như vậy sẽ trở thành một danh sách vào trước ra trước (FIFO), điều này rõ ràng là sai.
    
    Vì vậy, khi xem xét một cấu trúc dữ liệu là LIFO hay FIFO, ta cần xét tình trạng hiện tại ở bên trong container.

## Dùng mảng mô phỏng ngăn xếp

Có thể dùng mảng để mô phỏng ngăn xếp, như sau:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        int st[N];
        // Ở đây dùng st[0] (tức *st) để biểu thị số lượng phần tử trong ngăn xếp, đồng
        // thời cũng là chỉ số đỉnh ngăn xếp
        
        // Đẩy vào ngăn xếp (push):
        st[++*st] = var1;
        // Lấy đỉnh ngăn xếp (top):
        int u = st[*st];
        // Lấy ra khỏi ngăn xếp (pop): chú ý vấn đề vượt giới hạn, khi *st == 0 thì
        // không thể pop tiếp
        if (*st) --*st;
        // Làm rỗng ngăn xếp
        *st = 0;
        ```
    
    === "Python"
        ```python
        st = [0] * N
        # Ở đây dùng st[0] để biểu thị số lượng phần tử trong ngăn xếp, đồng thời cũng là chỉ số đỉnh ngăn xếp
        
        # Đẩy vào ngăn xếp (push):
        st[st[0] + 1] = var1
        st[0] = st[0] + 1
        # Lấy đỉnh ngăn xếp (top):
        u = st[st[0]]
        # Lấy ra khỏi ngăn xếp (pop): chú ý vấn đề vượt giới hạn, khi *st == 0 thì không thể pop tiếp
        if st[0]:
            st[0] = st[0] - 1
        # Làm rỗng ngăn xếp
        st[0] = 0
        ```

## Ngăn xếp trong C++ STL

STL trong C++ cũng cung cấp một container `std::stack`, trước khi sử dụng cần khai báo thư viện `stack`.

???+ info "Định nghĩa `stack` trong STL"
    ```cpp
    // clang-format off
    template<
        class T,
        class Container = std::deque<T>
    > class stack;
    ```
    
    `T` là kiểu dữ liệu cần lưu trữ trong stack.
    
    `Container` là kiểu container nền được dùng để lưu trữ các phần tử. Container này phải cung cấp các hàm sau với ngữ nghĩa thông thường:
    
    -   `back()`
    -   `push_back()`
    -   `pop_back()`
    
    Các container STL như `std::vector`, `std::deque` và `std::list` đều đáp ứng các yêu cầu này. Nếu không chỉ định, mặc định sẽ sử dụng `std::deque` làm container nền.

Container `stack` trong STL cung cấp hàng loạt hàm thành viên để gọi, trong đó các hàm thường dùng gồm có:

-   Truy cập phần tử
    -   `st.top()` trả về đỉnh ngăn xếp
-   Chỉnh sửa
    -   `st.push()` chèn tham số truyền vào lên đỉnh ngăn xếp
    -   `st.pop()` loại bỏ phần tử ở đỉnh ngăn xếp
-   Dung lượng
    -   `st.empty()` trả về ngăn xếp có rỗng hay không
    -   `st.size()` trả về số lượng phần tử

Ngoài ra, `std::stack` còn cung cấp một số toán tử. Thường dùng nhất là toán tử gán `=` để gán giá trị cho `stack`, ví dụ:

```cpp
// Tạo mới hai ngăn xếp st1 và st2
std::stack<int> st1, st2;

// Đẩy 1 vào st1
st1.push(1);

// Gán st1 cho st2
st2 = st1;

// Xuất ra phần tử đỉnh ngăn xếp của st2
cout << st2.top() << endl;
// Kết quả: 1
```

## Dùng list trong Python mô phỏng ngăn xếp

Trong Python, bạn có thể dùng danh sách (list) để mô phỏng một ngăn xếp:

???+ note "Cài đặt"
    ```python
    st = [5, 1, 4]
    
    # Dùng append() để thêm phần tử vào đỉnh ngăn xếp
    st.append(2)
    st.append(3)
    # >>> st
    # [5, 1, 4, 2, 3]
    
    # Dùng pop để lấy phần tử đỉnh ngăn xếp ra
    st.pop()
    # >>> st
    # [5, 1, 4, 2]
    
    # Dùng clear để làm rỗng ngăn xếp
    st.clear()
    ```

## Tài liệu tham khảo

1.  [std::stack - zh.cppreference.com](https://zh.cppreference.com/w/cpp/container/stack)
