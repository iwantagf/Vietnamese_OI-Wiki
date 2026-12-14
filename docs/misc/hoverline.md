author: mwsht, sshwy, ouuan, Ir1d, Henry-ZHR, hsfzLZH1

## Giới thiệu

Phạm vi áp dụng của phương pháp đường treo là một tập con của ngăn xếp đơn điệu. Cụ thể, phương pháp đường treo có thể được áp dụng cho các bài toán thỏa mãn các điều kiện sau:

-   Cần duy trì thông tin đơn điệu khi quét dãy;
-   Có thể giải quyết bằng ngăn xếp đơn điệu;
-   Không cần tìm kiếm nhị phân trên ngăn xếp đơn điệu.

Thoạt nhìn phương pháp đường treo có vẻ có thể bị thay thế và không quá hữu ích, nhưng khái niệm của phương pháp đường treo đơn giản hơn ngăn xếp đơn điệu, phù hợp hơn cho các bạn mới học OI tiếp cận và giải quyết các bài toán như hình chữ nhật con lớn nhất.

## Bài tập ví dụ

???+ note "[SPOJ HISTOGRA - Largest Rectangle in a Histogram](https://www.spoj.com/problems/HISTOGRA)"
    Tóm tắt đề: Trên một đường nằm ngang có $n$ hình chữ nhật có chiều rộng là $1$, hãy tìm diện tích hình chữ nhật con lớn nhất nằm bên trong các hình chữ nhật này.

Đường treo (hoverline) là một đoạn thẳng đứng có hai thuộc tính là vị trí ban đầu và chiều cao; miễn là đầu trên của nó không vượt quá chiều cao của hình chữ nhật tại vị trí hiện tại, nó có thể di chuyển sang trái hoặc sang phải.

Khi di chuyển một đường treo sang trái và phải, sao cho đầu trên của nó không vượt quá chiều cao hình chữ nhật tại vị trí hiện tại và không vượt ra ngoài biên, ta tìm được vị trí xa nhất có thể đạt tới ở cả hai phía trái và phải. Lúc này, diện tích mà đường treo quét qua chính là hình chữ nhật lớn nhất có thể chứa đường treo đó. Dễ thấy rằng hình chữ nhật con lớn nhất chắc chắn chứa một đường treo có vị trí ban đầu là $i$ và chiều cao là $a_i$. Độ phức tạp thời gian của quá trình này nếu duyệt thông thường là $O(n ^ 2)$, nhưng ta có thể dùng phương pháp đường treo để tối ưu xuống $O(n)$.

Ta xem xét cách tìm nhanh vị trí xa nhất bên trái mà đường treo có thể đạt tới.

### Quá trình

Định nghĩa $l_i$ là vị trí xa nhất bên trái tìm được hiện tại mà đường treo tại vị trí $i$ có thể mở rộng tới. Dễ thấy ban đầu $l_i = i$, ta cần kiểm tra xem có thể tiếp tục mở rộng sang trái nữa hay không:

-   Nếu hiện tại $l_i = 1$, tức là đã mở rộng tới biên, không thể tiếp tục.
-   Nếu hiện tại $a_i > a_{l_i - 1}$, thì từ vị trí hiện tại mà đường treo đã mở rộng tới, không thể mở rộng sang trái thêm nữa.
-   Nếu hiện tại $a_i \le a_{l_i - 1}$, thì đường treo hiện tại vẫn có thể mở rộng sang trái, hơn nữa những vị trí bên trái mà đường treo tại vị trí $l_i - 1$ có thể mở rộng tới, đường treo tại vị trí $i$ chắc chắn cũng có thể mở rộng tới. Do đó ta cập nhật $l_i$ thành $l_{l_i - 1}$ và tiếp tục thực hiện kiểm tra.

Thông qua phân tích khấu hao, có thể chứng minh mỗi $l_i$ chỉ bị các $l_j$ khác duyệt qua tối đa một lần, do đó độ phức tạp thời gian là $O(n)$.

### Cài đặt

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/misc/code/hoverline/hoverline_1.cpp"
    ```

???+ note "[UVa1619 Feel Good](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=4494)"
    Cho một dãy số có độ dài $n$, hãy tìm một đoạn con sao cho tích của giá trị nhỏ nhất trong đoạn con và tổng các phần tử trong đoạn con là lớn nhất. Yêu cầu trong trường hợp đạt giá trị thoải mái lớn nhất thì cực tiểu hóa độ dài, và trong trường hợp độ dài nhỏ nhất thì cực tiểu hóa chỉ số đầu mút bên trái.

Trong bài toán này, ta có thể duyệt giá trị nhỏ nhất: coi số $a_i$ tại mỗi vị trí là giá trị nhỏ nhất, rồi xét việc mở rộng từ $i$ sang trái và phải để tìm đoạn $[l, r]$ mở rộng tối đa về hai phía sao cho $\min\limits _ {j = l} ^ r a_j = a_i$. Như vậy bài toán đã được chuyển về mô hình phương pháp đường treo.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/misc/code/hoverline/hoverline_2.cpp"
    ```

## Hình chữ nhật con lớn nhất

???+ note "[P4147 Ngọc Thiềm Cung](https://www.luogu.com.cn/problem/P4147)"
    Cho một ma trận kích thước $n \times m$ gồm các ký tự `'F'` và `'R'`, hãy tìm diện tích $\times 3$ của hình chữ nhật con có diện tích lớn nhất sao cho mọi phần tử trong hình chữ nhật con này đều có giá trị là `'F'`.

Ta sẽ thấy mô hình của bài toán này rất giống với mô hình của bài toán đầu tiên. Phân tích kỹ sẽ nhận ra rằng nếu mỗi lần ta chỉ xét tất cả các phần tử trên một hàng nào đó, lấy khoảng cách tối đa mà phần tử tại vị trí $(x, y)$ có thể mở rộng lên trên làm độ dài đường treo tại vị trí đó, thì hình chữ nhật con lớn nhất chắc chắn là một trong các hình chữ nhật lớn nhất thu được bằng cách mở rộng các đường treo này sang trái và phải.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/misc/code/hoverline/hoverline_3.cpp"
    ```

## Bài tập luyện tập

-   [P1169「ZJOI2007」Chế tạo bàn cờ](https://www.luogu.com.cn/problem/P1169)
