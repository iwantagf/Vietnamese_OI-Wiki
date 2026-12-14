author: StudyingFather, Backl1ght, countercurrent-time, Ir1d, greyqz, MicDZ, ouuan, YOYO-UIAT

## Giới thiệu

Trong một số bài toán, khi chuyển dịch đoạn, có thể gặp trường hợp thao tác thêm phần tử hoặc xóa phần tử không thể thực hiện được. Khi chỉ có thao tác thêm không thực hiện được hoặc chỉ có thao tác xóa không thực hiện được, ta có thể sử dụng Rollback Mo's Algorithm để giải quyết bài toán trong thời gian $O(n \sqrt m)$. Tư tưởng cốt lõi của Rollback Mo's Algorithm là: nếu chỉ thực hiện được một thao tác, thì ta chỉ sử dụng đúng thao tác đó, phần còn lại giao cho thao tác quay lui (rollback) xử lý.

Rollback Mo's Algorithm được chia thành Rollback Mo's Algorithm chỉ sử dụng thao tác thêm và Rollback Mo's Algorithm chỉ sử dụng thao tác xóa. Dưới đây chỉ trình bày Rollback Mo's Algorithm chỉ sử dụng thao tác thêm; Rollback Mo's Algorithm chỉ sử dụng thao tác xóa chỉ khác một chút ở phần cài đặt thuật toán nên sẽ không trình bày lại.

## Bài tập ví dụ [JOISC 2014 Day1 Nghiên cứu lịch sử](https://loj.ac/problem/2874)

Cho một mảng $A$ có độ dài $n$ và $m$ truy vấn $(1 \leq n, m \leq 10^5)$, mỗi truy vấn yêu cầu tìm số có độ quan trọng lớn nhất trong đoạn $[L, R]$, và **in ra độ quan trọng của nó**. Độ quan trọng của một số $i$ được định nghĩa là $i$ nhân với số lần xuất hiện của $i$ trong đoạn.

Trong bài toán này, việc cập nhật đáp án khi thêm phần tử rất dễ, nhưng khi xóa phần tử lại khá khó. Bởi vì nếu việc thêm phần tử làm thay đổi đáp án, thì đáp án mới chắc chắn là độ quan trọng của số vừa được thêm vào; ngược lại, nếu sau khi xóa mà số có độ quan trọng lớn nhất trong đoạn bị thay đổi, rất khó để xác định số có độ quan trọng lớn nhất mới là số nào. Do đó, Mo's Algorithm thông thường rất khó giải quyết bài toán này.

## Quy trình

-   Chia khối dãy ban đầu. Sắp xếp các truy vấn theo thứ tự tăng dần với khóa chính là chỉ số khối chứa đầu mút trái, và khóa phụ là đầu mút phải.
-   Xử lý lần lượt các truy vấn:
    -   Nếu khối $B$ chứa đầu mút trái của truy vấn hiện tại khác với khối chứa đầu mút trái của truy vấn trước đó, thì khởi tạo đầu mút trái của đoạn Mo's Algorithm bằng đầu mút phải của $B$ cộng $1$, và khởi tạo đầu mút phải của đoạn Mo's Algorithm bằng đầu mút phải của $B$;
    -   Nếu đầu mút trái và đầu mút phải của truy vấn nằm trong cùng một khối, thì duyệt trực tiếp đoạn đó để trả lời truy vấn;
    -   Nếu đầu mút trái và đầu mút phải của truy vấn nằm ở hai khối khác nhau:
        -   Nếu đầu mút phải của truy vấn lớn hơn đầu mút phải của đoạn Mo's Algorithm, thì liên tục mở rộng đầu mút phải cho đến khi đầu mút phải của đoạn Mo's Algorithm bằng với đầu mút phải của truy vấn;
        -   Liên tục mở rộng đầu mút trái của đoạn Mo's Algorithm cho đến khi đầu mút trái của đoạn Mo's Algorithm bằng với đầu mút trái của truy vấn;
        -   Trả lời truy vấn;
        -   Hoàn tác các thay đổi ở đầu mút trái của đoạn Mo's Algorithm, đưa đầu mút trái của đoạn Mo's Algorithm quay lui về lại đầu mút phải của $B$ cộng $1$.

## Chứng minh độ phức tạp

Giả sử kích thước khối của Rollback Mo's Algorithm là $b$:

-   Đối với các truy vấn có đầu mút trái và phải nằm trong cùng một khối, có thể tính trong thời gian $O(b)$;
-   Đối với các truy vấn khác, xét các truy vấn có đầu mút trái nằm trong cùng một khối, đầu mút phải của chúng tăng đơn điệu, nên độ phức tạp thời gian di chuyển đầu mút phải là $O(n)$, còn đầu mút trái trong mỗi truy vấn di chuyển không quá $b$. Vì có $\frac{n}{b}$ khối nên tổng độ phức tạp là $O(mb+\frac{n^2}{b})$, chọn $b=\frac{n}{\sqrt{m}}$ là tối ưu, độ phức tạp thời gian là $O(n\sqrt{m})$.

## Cài đặt

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/misc/code/rollback-mo-algo/rollback-mo-algo_1.cpp"
    ```

## Tài liệu tham khảo

-   [Rollback Mo's Algorithm và ứng dụng đơn giản | Parsnip's Blog](https://www.cnblogs.com/Parsnip/p/10969989.html)
