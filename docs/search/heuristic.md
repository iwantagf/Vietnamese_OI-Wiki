Trang này sẽ giới thiệu ngắn gọn về tìm kiếm heuristic và cách sử dụng.

## Định nghĩa

Tìm kiếm heuristic (tiếng Anh: heuristic search) là một thuật toán tìm kiếm đưa thêm hàm heuristic (hàm ước lượng) vào trên cơ sở thuật toán tìm kiếm thông thường.

Hàm heuristic dựa trên thông tin sẵn có để ước lượng giá trị cho từng nhánh tìm kiếm, từ đó lựa chọn nhánh đi. Nói một cách đơn giản, tìm kiếm heuristic là phân tích cả trường hợp chọn và không chọn, qua đó lựa chọn lời giải tốt hơn hoặc loại bỏ các lời giải không hợp lệ.

## Bài tập ví dụ

Do khái niệm khá trừu tượng, ở đây chúng ta sẽ dùng bài tập ví dụ để giải thích.

???+ note "[「NOIP2005 Bảng Phổ cập」Hái thuốc](https://www.luogu.com.cn/problem/P1048)"
    Tóm tắt đề bài: Có $N$ loại vật phẩm và một chiếc ba lô có sức chứa $W$. Mỗi loại vật phẩm có hai thuộc tính là trọng lượng $w_i$ và giá trị $v_i$. Yêu cầu chọn một số vật phẩm (mỗi loại chỉ được chọn một lần) bỏ vào ba lô sao cho tổng giá trị của các vật phẩm trong ba lô là lớn nhất, và tổng trọng lượng của các vật phẩm trong ba lô không vượt quá sức chứa của ba lô.

??? note "Hướng dẫn giải"
    Ta viết một hàm ước lượng $f$ để cắt tỉa toàn bộ các nhánh $0$ vô ích (tức là cắt bỏ hàng loạt các nhánh không chọn vô dụng).
    
    Quá trình hoạt động của hàm ước lượng $f$ như sau:
    
    Khi chọn cây thuốc, ta kiểm tra xem có vượt quá trọng lượng quy định hay không (cắt tỉa tính khả thi); khi không chọn cây thuốc này, ta kiểm tra xem tổng giá trị các cây thuốc còn lại + giá trị hiện có có lớn hơn lời giải tối ưu tìm được hiện tại hay không (cắt tỉa tính tối ưu).

??? note "Mã nguồn mẫu"
    ```cpp
    --8<-- "docs/search/code/heuristic/heuristic_1.cpp"
    ```
