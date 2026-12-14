author: Tiphereth-A, ShaoChenHeng, Enter-tainer, ksyx, c-forrest, StudyingFather, H-J-Granger, iamtwz, imp2002, Ir1d, kenlig, LeBronGod, Marcythm, MegaOwIer, NachtgeistW, ouuan, Patchouliys, Soohti, TianKong-y, sun2snow

## Giới thiệu

DP xác suất được dùng để giải quyết các bài toán xác suất và kỳ vọng; bạn nên có kiến thức cơ bản về [Xác suất & Kỳ vọng](../math/probability/exp-var.md) trước. Thông thường, khi giải bài toán xác suất ta cần duyệt xuôi, còn khi giải bài toán kỳ vọng ta dùng duyệt ngược. Nếu công thức chuyển trạng thái được định nghĩa có vấn đề hậu hiệu (phụ thuộc vòng), ta còn cần dùng [Khử Gauss](../math/numerical/gauss.md) để tối ưu. DP xác suất cũng thường kết hợp với các kiến thức khác để ra đề, ví dụ như [Nén trạng thái](./state.md), chuyển trạng thái DP trên cây, v.v.

## DP xác suất

Dạng bài này áp dụng đẩy xuôi (forward DP), tức là suy từ trạng thái ban đầu đến kết quả. Tương tự như DP thông thường, điểm khó vẫn nằm ở việc xây dựng công thức chuyển trạng thái, chỉ là các bài toán này được lồng ghép thêm kiến thức về lý thuyết xác suất.

### Bài tập ví dụ

???+ example "[Codeforces 148D Bag of mice](https://codeforces.com/problemset/problem/148/D)"
    Trong túi có $w$ con chuột trắng và $b$ con chuột đen, công chúa và rồng lần lượt bốc chuột từ trong túi. Ai bốc được chuột trắng trước thì thắng; nếu trong túi không còn chuột nào mà vẫn chưa có ai bốc được chuột trắng thì rồng thắng. Công chúa mỗi lần bốc một con chuột, còn rồng sau mỗi lần bốc một con chuột sẽ có một con chuột khác chạy thoát ra ngoài. Chuột được bốc và chuột chạy thoát mỗi lần đều là ngẫu nhiên. Công chúa bốc trước. Hỏi xác suất công chúa thắng.

??? note "Lời giải"
    Đặt $f_{i,j}$ là xác suất công chúa thắng khi đến lượt công chúa và trong túi còn $i$ con chuột trắng, $j$ con chuột đen. Khởi tạo biên: $f_{0,j}=0$ vì hết chuột trắng thì rồng thắng, $f_{i,0}=1$ vì bốc một con chắc chắn là chuột trắng, công chúa thắng.
    Xét phép chuyển trạng thái của $f_{i,j}$:
    
    -   Công chúa bốc được một con chuột trắng, công chúa thắng. Xác suất là $\dfrac{i}{i+j}$.
    -   Công chúa bốc được một con chuột đen, rồng bốc được một con chuột trắng, rồng thắng. Xác suất là $\dfrac{j}{i+j}\cdot\dfrac{i}{i+j-1}$.
    -   Công chúa bốc được một con chuột đen, rồng bốc được một con chuột đen, chạy thoát một con chuột đen, chuyển sang trạng thái $f_{i,j-3}$. Xác suất là $\dfrac{j}{i+j}\cdot\dfrac{j-1}{i+j-1}\cdot\dfrac{j-2}{i+j-2}$.
    -   Công chúa bốc được một con chuột đen, rồng bốc được một con chuột đen, chạy thoát một con chuột trắng, chuyển sang trạng thái $f_{i-1,j-2}$. Xác suất là $\dfrac{j}{i+j}\cdot\dfrac{j-1}{i+j-1}\cdot\dfrac{i}{i+j-2}$.
    
    Vì xét xác suất công chúa thắng nên trường hợp thứ hai không tham gia vào phép tính. Đồng thời phải đảm bảo hai trường hợp sau hợp lệ, nên cần kiểm tra giá trị của $i,j$: để thỏa mãn trường hợp thứ ba cần ít nhất 3 con chuột đen, để thỏa mãn trường hợp thứ tư cần có 1 con chuột trắng và 2 con chuột đen.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/dp/code/probability/probability_1.cpp"
    ```

### Bài tập luyện tập

-   [POJ3071 Football](http://poj.org/problem?id=3071)
-   [CodeForces 768D Jon and Orbs](https://codeforces.com/problemset/problem/768/D)

## DP kỳ vọng

### Bài tập ví dụ

???+ example "[POJ2096 Collecting Bugs](http://poj.org/problem?id=2096)"
    Một phần mềm có $s$ hệ thống con và có thể phát sinh $n$ loại bug. Một người mỗi ngày tìm thấy một bug; bug này thuộc về một phân loại bug nào đó và cũng thuộc về một hệ thống con nào đó. Xác suất mỗi bug thuộc về một hệ thống con là $\dfrac{1}{s}$, thuộc về một phân loại bug là $\dfrac{1}{n}$. Tìm số ngày kỳ vọng để phát hiện đủ $n$ loại bug và cả $s$ hệ thống con đều đã tìm thấy bug.

??? note "Lời giải"
    Gọi $f_{i,j}$ là số ngày kỳ vọng để đạt đến trạng thái mục tiêu khi đã tìm thấy $i$ phân loại bug và bug ở $j$ hệ thống con. Trạng thái mục tiêu ở đây là tìm thấy $n$ phân loại bug và bug ở $s$ hệ thống con. Khi đó ta có $f_{n,s}=0$, vì đã đạt trạng thái mục tiêu nên không cần thêm ngày nào để tìm bug nữa, từ đó bắt đầu truy hồi ngược từ trạng thái mục tiêu, đáp án là $f_{0,0}$.
    
    Xét phép chuyển trạng thái của $f_{i,j}$:
    
    -   $f_{i,j}$, phát hiện một bug thuộc $i$ phân loại bug đã tìm thấy và thuộc $j$ hệ thống con đã tìm thấy, xác suất là $p_1=\dfrac{i}{n}\cdot\dfrac{j}{s}$.
    -   $f_{i,j+1}$, phát hiện một bug thuộc $i$ phân loại bug đã tìm thấy và không thuộc các hệ thống con đã tìm thấy, xác suất là $p_2=\dfrac{i}{n}\cdot(1-\dfrac{j}{s})$.
    -   $f_{i+1,j}$, phát hiện một bug không thuộc các phân loại bug đã tìm thấy và thuộc $j$ hệ thống con đã tìm thấy, xác suất là $p_3=(1-\dfrac{i}{n})\cdot\dfrac{j}{s}$.
    -   $f_{i+1,j+1}$, phát hiện một bug không thuộc các phân loại bug đã tìm thấy và không thuộc các hệ thống con đã tìm thấy, xác suất là $p_4=(1-\dfrac{i}{n})\cdot(1-\dfrac{j}{s})$.
    
    Lại áp dụng tính chất tuyến tính của kỳ vọng, ta thu được công thức chuyển trạng thái:
    
    $$
    \begin{aligned}
    f_{i,j} &= p_1\cdot f_{i,j}+p_2\cdot f_{i,j+1}+p_3\cdot f_{i+1,j}+p_4\cdot f_{i+1,j+1} + 1\\
    &= \dfrac{p_2\cdot f_{i,j+1}+p_3\cdot f_{i+1,j}+p_4\cdot f_{i+1,j+1}+1}{1-p_1}
    \end{aligned}
    $$

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/dp/code/probability/probability_2.cpp"
    ```

???+ example "[「NOIP2016」Đổi phòng học](http://uoj.ac/problem/262)"
    Ngưu Ngưu phải học $n$ tiết học, tiết thứ $i$ học ở phòng $c_i$, có thể xin đổi sang phòng $d_i$ với xác suất xin thành công là $p_i$, tối đa có thể xin đổi $m$ tiết. Sau khi học xong tiết thứ $i$ phải đi bộ đến phòng học của tiết thứ $i+1$. Cho một đồ thị gồm $v$ phòng học và $e$ con đường, việc di chuyển sẽ tiêu hao thể lực. Hỏi nên xin đổi những môn nào để giá trị kỳ vọng của tổng thể lực tiêu hao khi di chuyển giữa các phòng học là nhỏ nhất, tức là tìm tổng quãng đường kỳ vọng nhỏ nhất.

??? note "Lời giải"
    Đối với đồ thị vô hướng liên thông này, trước tiên dùng Floyd để tìm đường đi ngắn nhất, tạo thuận lợi cho việc chuyển trạng thái sau này. Coi mỗi bước di chuyển là một giai đoạn (từ tiết thứ $i$ đến tiết thứ $i+1$ là di chuyển một bước), khi đó ở mỗi bước có xác suất $p_i$ đến phòng $d_i$ (tuy nhiên trong tất cả các $d_i$ chỉ được chọn tối đa $m$ tiết), và có xác suất $1-p_i$ đến phòng $c_i$. Yêu cầu tìm tổng quãng đường kỳ vọng nhỏ nhất sau khi đi hết $n$ giai đoạn.
    
    Định nghĩa $f_{i,j,0/1}$ là tổng quãng đường kỳ vọng nhỏ nhất tính đến tiết thứ $i$, bao gồm cả tiết này đã dùng $j$ lần cơ hội đổi phòng học, và ở tiết này không đổi (0) hay có đổi (1) phòng học. Khi đó đáp án là $\min \{f_{n,i,0},f_{n,i,1}\} ,i\in[0,m]$. Chú ý giá trị biên $f_{1,0,0}=f_{1,1,1}=0$.
    
    Xét phép chuyển trạng thái của $f_{i,j,0/1}$:
    
    -   Nếu giai đoạn này không đổi, tức là $f_{i,j,0}$. Có thể chuyển từ trạng thái lần trước không đổi, khi đó là $f_{i-1,j,0}+w_{c_{i-1},c_{i}}$; cũng có thể chuyển từ trạng thái lần trước có đổi, ở đây kết hợp kiến thức xác suất có điều kiện và xác suất toàn phần có thể phân tích được $f_{i-1,j,1}+w_{d_{i-1},c_{i}}\cdot p_{i-1}+w_{c_{i-1},c_{i}}\cdot (1-p_{i-1})$, ta có công thức chuyển trạng thái:
    
    $$
    \begin{aligned}
    f_{i,j,0}=\min(f_{i-1,j,0}+w_{c_{i-1},c_{i}},f_{i-1,j,1}+w_{d_{i-1},c_{i}}\cdot p_{i-1}+w_{c_{i-1},c_{i}}\cdot (1-p_{i-1}))
    \end{aligned}
    $$
    
    -   Nếu giai đoạn này có đổi, tức là $f_{i,j,1}$. Tương tự, có thể chuyển từ trạng thái lần trước không đổi, hoặc từ trạng thái lần trước có đổi. Khi đó gặp trường hợp không đổi thì nhân với $(1-p_i)$, gặp trường hợp có đổi thì nhân với $p_i$, duyệt tất cả các trường hợp có thể xảy ra và tính toán là được. Ở đây không liệt kê lại chi tiết từng trường hợp chuyển trạng thái nữa; qua ví dụ của giai đoạn trên, bạn hoàn toàn có thể tự viết ra công thức chuyển trạng thái cho trường hợp này một cách dễ dàng.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/dp/code/probability/probability_3.cpp"
    ```

So sánh hai bài toán này có thể thấy, trong bài toán DP kỳ vọng, việc đề bài yêu cầu tính một giá trị cố định hay tìm lời giải tối ưu sẽ ảnh hưởng phần nào đến cách chuyển trạng thái; nhưng dù là DP tính xác suất hay DP tính kỳ vọng thì cũng không thể tách rời kiến thức xác suất cùng các bước lập và rút gọn công thức, những chi tiết cần suy nghĩ khi viết công thức chuyển trạng thái cũng tương tự nhau.

### Bài tập luyện tập

-   [HDU3853 LOOPS](https://acm.hdu.edu.cn/showproblem.php?pid=3853)
-   [HDU4035 Maze](https://acm.hdu.edu.cn/showproblem.php?pid=4035)
-   [「SCOI2008」Màn thưởng](https://www.luogu.com.cn/problem/P2473)

## DP có hậu hiệu

### Bài tập ví dụ

???+ example "[CodeForces 24D Broken robot](https://codeforces.com/problemset/problem/24/D)"
    Cho một vùng ma trận kích thước $n \times m$. Một con robot ban đầu ở hàng thứ $x$, cột thứ $y$; ở mỗi bước robot sẽ chọn một trong các hành động sau với xác suất bằng nhau: đứng yên tại chỗ, dịch sang trái một bước, dịch sang phải một bước, dịch xuống dưới một bước. Nếu robot ở biên thì sẽ không di chuyển ra ngoài vùng ma trận. Hỏi số bước kỳ vọng để robot đi tới hàng cuối cùng.

??? note "Lời giải"
    Khi $m=1$, mỗi lần có xác suất $\dfrac{1}{2}$ đứng yên và xác suất $\dfrac{1}{2}$ đi xuống một ô, đáp án là $2\cdot (n-x)$.
    Đặt $f_{i,j}$ là số bước kỳ vọng để robot xuất phát từ hàng thứ i cột thứ j đi tới hàng thứ $n$, trạng thái cuối là $f_{n,j}=0$.
    Do robot chọn đứng yên tại chỗ, sang trái một bước, sang phải một bước, xuống dưới một bước với xác suất bằng nhau, xét phép chuyển trạng thái của $f_{i,j}$:
    
    -   $f_{i,1}=\dfrac{1}{3}\cdot(f_{i+1,1}+f_{i,2}+f_{i,1})+1$
    -   $f_{i,j}=\dfrac{1}{4}\cdot(f_{i,j}+f_{i,j-1}+f_{i,j+1}+f_{i+1,j})+1$
    -   $f_{i,m}=\dfrac{1}{3}\cdot(f_{i,m}+f_{i,m-1}+f_{i+1,m})+1$
    
    Giữa các hàng chỉ có thể di chuyển xuống dưới nên thỏa mãn tính không hậu hiệu. Giữa các cột có thể di chuyển qua trái hoặc phải, trong quá trình di chuyển có thể tạo thành chu trình nên không thỏa mãn tính không hậu hiệu.
    Sau khi biến đổi phương trình, ta thu được:
    
    -   $2f_{i,1}-f_{i,2}=3+f_{i+1,1}$
    -   $3f_{i,j}-f_{i,j-1}-f_{i,j+1}=4+f_{i+1,j}$
    -   $2f_{i,m}-f_{i,m-1}=3+f_{i+1,m}$
    
    Do đây là truy hồi ngược nên mọi giá trị $f_{i+1,j}$ đều đã biết.
    Vì có $m$ cột nên vế phải tương ứng với một vector cột $m$ hàng, vế trái là ma trận $m$ hàng $m$ cột. Sử dụng ma trận mở rộng, ta thu được ma trận kích thước $m$ hàng $m+1$ cột, sau đó dùng [Khử Gauss](../math/numerical/gauss.md) là có thể giải ra đáp án.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/dp/code/probability/probability_4.cpp"
    ```

### Bài tập luyện tập

-   [HDU 4418 Time Travel](https://acm.hdu.edu.cn/showproblem.php?pid=4418)
-   [「HNOI2013」Đi dạo](https://loj.ac/problem/2383)

## Tài liệu tham khảo

[Tổng kết DP xác suất của kuangbin](https://www.cnblogs.com/kuangbin/archive/2012/10/02/2710606.html)
