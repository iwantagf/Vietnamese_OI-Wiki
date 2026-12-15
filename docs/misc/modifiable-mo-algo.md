author: StudyingFather, Backl1ght, countercurrent-time, Ir1d, greyqz, MicDZ, ouuan, renbaoshuo, Lixuannan

Hãy đảm bảo bạn đã nắm vững thuật toán Mo's Algorithm cơ bản. Nếu bạn chưa biết, hãy đọc trước bài [Mo's Algorithm cơ bản](./mo-algo.md).

## Đặc điểm

Mo's Algorithm cơ bản không hỗ trợ các thao tác cập nhật (sửa đổi).

Giống như trong Quy hoạch động (DP), ta có thể thêm một chiều **thời gian** để ghi lại thời điểm thao tác, giúp thuật toán hỗ trợ cập nhật.

Chiều thời gian biểu thị số lần cập nhật đã trải qua.

Tức là biến truy vấn $[l,r]$ thành $[l,r,\text{time}]$.

Khi đó, tọa độ của chúng ta cũng có thể di chuyển trên chiều thời gian, tức là $[l,r,\text{time}]$ có thêm một chiều để di chuyển, có thể biến đổi thành:

-   $[l-1,r,\text{time}]$
-   $[l+1,r,\text{time}]$
-   $[l,r-1,\text{time}]$
-   $[l,r+1,\text{time}]$
-   $[l,r,\text{time}-1]$
-   $[l,r,\text{time}+1]$

Các bước chuyển trạng thái như vậy cũng chỉ tốn $O(1)$, nhưng khi sắp xếp ta có thêm một khóa nữa, chỉ cần xử lý thêm một chút là được.

Ta có thể sử dụng phương pháp sắp xếp và chuyển trạng thái tương tự như Mo's Algorithm cơ bản để đạt độ phức tạp $O(n^{5/3})$.

Lần này, cách sắp xếp của chúng ta là chia thành các khối kích thước $n^{2/3}$ (tổng cộng $n^{1/3}$ khối), với khóa thứ nhất là chỉ số khối chứa đầu mút trái, khóa thứ hai là chỉ số khối chứa đầu mút phải, và khóa thứ ba là thời gian.

???+ note "Kích thước khối tối ưu và phân tích độ phức tạp thời gian"
    Giả sử dãy có độ dài $n$, có $m$ truy vấn và $t$ lần cập nhật.
    
    Khóa thứ hai trong cách sắp xếp của Mo's Algorithm có cập nhật là chỉ số khối chứa đầu mút phải, khác với Mo's Algorithm cơ bản.
    
    Hãy thử nghĩ xem, nếu không chia khối cho đầu mút phải:
    
    -   Đầu mút phải không theo thứ tự sẽ di chuyển $n$ lần cho mỗi truy vấn.
    -   Đầu mút phải có thứ tự sẽ kéo theo thời gian bị xáo trộn, khiến mỗi truy vấn phải di chuyển $t$ lần trên chiều thời gian.
    
    Dù là trường hợp nào, chi phí thời gian phát sinh đều không thể chấp nhận được.
    
    Tiếp theo, ta phân tích độ phức tạp thời gian.
    
    Đặt kích thước khối là $s$, khi đó có $\dfrac{n}{s}$ khối. Với cặp khối $i$ và khối $j$, gọi $q_{i,j}$ là số truy vấn có đầu mút trái nằm trong khối $i$ và đầu mút phải nằm trong khối $j$.
    
    Trong mỗi "nhóm" các truy vấn $(i,j)$ mà đầu mút trái và phải không đổi khối, mỗi lần di chuyển đầu mút tốn $O(s)$ và thời gian tăng đơn điệu nên tốn $O(t)$.
    
    Thời gian chuyển khối của hai đầu mút trái và phải là không đáng kể.
    
    Biểu diễn bằng công thức sẽ là:
    
    $$
    \begin{aligned}
    &\sum_{i=1}^{n/s}\sum_{j=i+1}^{n/s}(q_{i,j}\cdot s+t)\\
    =&ms+\left(\dfrac{n}{s}\right)^2t\\
    =&ms+\dfrac{n^2t}{s^2}
    \end{aligned}
    $$
    
    Xét việc lấy đạo hàm để tìm giá trị cực tiểu của biểu thức này. Đặt $f(s)=ms+\dfrac{n^2t}{s^2}$. Khi đó $f'(s)=m-\dfrac{2n^2t}{s^3}=0$.
    
    Suy ra $s=\sqrt[3]{\dfrac{2n^2t}{m}}=\dfrac{2^{1/3}n^{2/3}t^{1/3}}{m^{1/3}}=s_0$.
    
    Nghĩa là khi chọn kích thước khối bằng $\dfrac{n^{2/3}t^{1/3}}{m^{1/3}}$, ta thu được độ phức tạp thời gian tối ưu là $O\left(n^{2/3}m^{2/3}t^{1/3}\right)$.
    
    Độ phức tạp $O\left(n^{5/3}\right)$ thường được nhắc đến chính là khi coi $n,m,t$ có cùng bậc độ lớn.
    
    Trong thực tế cài đặt, vẫn khuyến nghị chọn $n^{2/3}$ làm kích thước khối.

## Bài tập ví dụ

???+ note "Bài tập ví dụ [「Đội tuyển Quốc gia」Đếm màu / Bảo trì hàng đợi](https://www.luogu.com.cn/problem/P1903)"
    Tóm tắt đề bài: Cho bạn một dãy số và M thao tác thuộc hai loại:
    
    1.  Sửa đổi số tại một vị trí nào đó trên dãy
    2.  Truy vấn số lượng giá trị phân biệt trong đoạn $[l,r]$ (nhiều số giống nhau chỉ tính là một)

Nếu không có thao tác 1 (sửa đổi), ta có thể giải bằng Mo's Algorithm cơ bản.

Tuy nhiên, đề bài còn có thao tác cập nhật điểm, nên ta sử dụng **Mo's Algorithm có cập nhật**.

### Quy trình

Trước hết xét cách làm của Mo's Algorithm cơ bản:

-   Mỗi khi mở rộng đoạn, với mỗi số được thêm vào, ta kiểm tra số lần nó đã xuất hiện; nếu trước khi thêm số lần xuất hiện của số này bằng $0$, điều đó có nghĩa đây là một giá trị mới, đáp án $+1$. Sau đó tăng số lần xuất hiện của số này thêm $1$.
-   Mỗi khi thu hẹp đoạn, với mỗi số bị xóa đi, ta kiểm tra số lần xuất hiện của nó sau khi xóa; nếu sau khi xóa số lần xuất hiện của số này bằng $0$, điều đó có nghĩa giá trị này đã bị xóa hết khỏi đoạn hiện tại, tức là đoạn hiện tại giảm đi một màu, đáp án $-1$. Sau đó giảm số lần xuất hiện của số này đi $1$.

Bây giờ xét đến thao tác cập nhật:

-   Cập nhật điểm là sửa đổi số tại một vị trí nào đó. Giả sử chúng ta chuyển từ một truy vấn đã trải qua $i$ lần cập nhật sang một truy vấn đã trải qua $j$ lần cập nhật với $i<j$, ta cần áp dụng lần lượt các thao tác cập nhật từ thứ $i+1$ đến thứ $j$.
-   Nếu $j<i$, ta cần hoàn tác lần lượt các thao tác cập nhật từ thứ $i$ về thứ $j+1$.

Làm thế nào để áp dụng một thao tác cập nhật? Giả sử một thao tác cập nhật sửa màu tại vị trí $pos$, màu ban đầu tại $pos$ là $a$, màu sau khi sửa là $b$, và giả sử đoạn hiện tại của Mo's Algorithm đang mở rộng đến $[l,r]$.

-   Áp dụng thao tác cập nhật này: Trước tiên ta kiểm tra xem $pos$ có nằm trong đoạn $[l,r]$ hay không. Nếu có, việc này tương đương với xóa màu $a$ khỏi đoạn, thêm màu $b$ vào đoạn, đồng thời đổi màu tại vị trí $pos$ của dãy màu hiện tại thành $b$. Nếu không nằm trong đoạn $[l,r]$, ta chỉ cần sửa trực tiếp phần tử thứ $pos$ của dãy màu hiện tại thành $b$.
-   Hoàn tác thao tác cập nhật này: Tương đương với việc áp dụng một thao tác sửa phần tử thứ $pos$ từ màu $b$ thành màu $a$.

Nhờ vậy, bài toán này đã được giải quyết dễ dàng bằng Mo's Algorithm có cập nhật!

### Cài đặt

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/misc/code/modifiable-mo-algo/modifiable-mo-algo_1.cpp"
    ```
