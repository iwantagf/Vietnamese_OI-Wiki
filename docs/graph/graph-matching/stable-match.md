## Giới thiệu

**Bài toán cặp ghép ổn định** (stable matching problem) là một bài toán kinh điển trong tối ưu hóa tổ hợp và lý thuyết trò chơi hợp tác. So với bài toán cặp ghép trên đồ thị truyền thống, cặp ghép ổn định đưa vào ràng buộc về sở thích cá nhân và tính ổn định, khiến việc thiết kế thuật toán phụ thuộc nhiều hơn vào thứ tự ưu tiên thay vì chỉ cấu trúc đồ thị đơn thuần. Trong mô hình của bài toán cặp ghép ổn định, mỗi cá nhân có một thứ tự ưu tiên đối với các đối tượng ghép đôi tiềm năng, và bài toán mong muốn thiết lập một quan hệ cặp ghép ổn định giữa họ. Trong một cặp ghép ổn định, không tồn tại bất kỳ nhóm cá nhân nào có thể thông đồng rời bỏ kết quả cặp ghép hiện tại để đạt được lựa chọn tốt hơn. Cặp ghép ổn định và các bài toán liên quan được ứng dụng rộng rãi trong thị trường lao động, tuyển sinh đại học, phân bổ nguồn lực y tế, v.v.

Trong lập trình thi đấu, bài toán cặp ghép ổn định thường gặp nhất là cặp ghép một-một trong thị trường hai phía, tức bài toán hôn nhân ổn định. Bài viết này sẽ tập trung giới thiệu bài toán hôn nhân ổn định và các thuật toán liên quan.

## Bài toán hôn nhân ổn định

Bài toán hôn nhân ổn định (stable marriage problem) là bài toán cặp ghép ổn định được nghiên cứu sớm nhất. Tương tự như cặp ghép trên đồ thị hai phía, nó có thể được mô tả như một bài toán ghép đôi trên thị trường hôn nhân: giả sử có một số nam và một số nữ, mỗi người đều có một thứ tự ưu tiên đối với người khác giới, mục tiêu là tìm một cách ghép đôi sao cho không có cặp nam nữ nào thà bỏ đối tượng ghép đôi hiện tại của mình để chọn nhau.

### Mô tả bài toán

Thị trường ghép đôi gồm một số nam $M$ và một số nữ $W$. Mỗi người đều có thứ tự ưu tiên nghiêm ngặt đối với người khác giới:

-   Với mỗi người nam $m\in M$, tồn tại một thứ tự toàn phần nghiêm ngặt $\preceq_m$ trên tập hợp $W\cup\{m\}$;
-   Với mỗi người nữ $w\in W$, tồn tại một thứ tự toàn phần nghiêm ngặt $\preceq_w$ trên tập hợp $M\cup\{w\}$.

Ngoài việc so sánh giữa những người khác giới với nhau, mỗi người còn đưa chính bản thân mình vào thứ tự ưu tiên này. Điều này có nghĩa là người đó chỉ chấp nhận những người khác giới được ưu tiên hơn việc độc thân; những người khác giới này được gọi là **chấp nhận được** (acceptable). Hiển nhiên, thứ tự ưu tiên của những người khác giới không chấp nhận được là không quan trọng; về nguyên tắc, chỉ cần đưa ra thứ tự ưu tiên giữa những người khác giới chấp nhận được là đủ. Do đó, các sở thích có tồn tại người khác giới không chấp nhận được còn được gọi là sở thích với danh sách không đầy đủ (preferences with incomplete lists).

???+ example "Ví dụ"
    Giả sử $m$ là một người nam, $w_1,w_2,w_3$ là ba người nữ, và có quan hệ ưu tiên $w_1\prec_m m \prec_m w_2\prec_m w_3$. Khi đó, người nam $m$ thích độc thân hơn là ghép đôi với người nữ $w_1$; thích ghép đôi với người nữ $w_2$ hơn là độc thân; và thích ghép đôi với người nữ $w_3$ hơn là ghép đôi với người nữ $w_2$. Đối với người nam $m$, người nữ $w_1$ là không chấp nhận được, còn các người nữ $w_2,w_3$ là chấp nhận được.

Một **cặp ghép** (matching) $\mu:M\cup W\rightarrow M\cup W$ trên thị trường cần thỏa mãn các tính chất sau:

-   Mỗi người chỉ có thể ghép đôi với người khác giới hoặc chính bản thân mình, tức là với mọi $m\in M$ đều có $\mu(m)\in W\cup\{m\}$ và với mọi $w\in W$ đều có $\mu(w)\in M\cup\{w\}$.
-   Cặp ghép có tính tương hỗ, tức là với mọi $i\in M\cup W$ đều có $i = \mu(\mu(i))$.

Trong một cặp ghép $\mu$ có thể tồn tại hai loại yếu tố gây mất ổn định:

-   Nếu tồn tại cá nhân $i\in M\cup W$ sao cho $\mu(i)\prec_i i$, nghĩa là so với đối tượng ghép đôi hiện tại, cá nhân $i$ thà độc thân còn hơn, thì $i$ được gọi là **cá nhân cản trở** (blocking individual) của cặp ghép $\mu$.
-   Nếu tồn tại một cặp khác giới $m\in M$ và $w\in W$ sao cho $\mu(m)\prec_m w$ và $\mu(w)\prec_w m$, nghĩa là so với đối tượng ghép đôi hiện tại của mỗi người, người nam $m$ và người nữ $w$ đều mong muốn ở bên nhau hơn, thì $(m,w)$ được gọi là **cặp cản trở** (blocking pair) của cặp ghép $\mu$.

Nếu một cặp ghép $\mu$ vừa không tồn tại cá nhân cản trở, vừa không tồn tại cặp cản trở, thì cặp ghép $\mu$ được gọi là **ổn định** (stable). Trong một cặp ghép ổn định, không ai có thể phá vỡ cục diện hiện tại: người độc thân không tìm được người sẵn lòng ở bên mình; người đã kết hôn vừa không muốn ly hôn để độc thân, vừa không tìm được người sẵn lòng bỏ trốn cùng mình.

Bài toán cặp ghép ổn định đặt câu hỏi: với một bộ thứ tự ưu tiên cho trước bất kỳ, liệu có luôn tồn tại một cặp ghép ổn định hay không? Nếu có, làm thế nào để tìm ra cặp ghép ổn định đó?

### Thuật toán Gale–Shapley

Gale và Shapley vào năm 1962 đã đề xuất **thuật toán chấp nhận trì hoãn** (deferred acceptance algorithm), có thể tìm ra một cặp ghép ổn định cho bất kỳ bộ thứ tự ưu tiên cho trước nào. Do đó, cặp ghép ổn định chắc chắn luôn tồn tại.

Thuật toán Gale–Shapley có hai phiên bản đối xứng nhau, tương ứng với việc bên nam cầu hôn và bên nữ cầu hôn. Lấy thuật toán Gale–Shapley bên nam cầu hôn làm ví dụ, quy trình thuật toán như sau:

1.  Khi bắt đầu thuật toán, mỗi người nữ được xem như đang giữ lại lời cầu hôn dành cho chính bản thân cô ấy, và mỗi người nam đều được đánh dấu là đang hoạt động.
2.  Người nam đang hoạt động sẽ cầu hôn người nữ mà anh ta thích nhất trong số những người nữ chấp nhận được mà anh ta chưa từng cầu hôn; nếu không tồn tại người nữ như vậy thì không cần thao tác gì. Bất kể có cầu hôn hay không, đánh dấu tất cả nam giới là không hoạt động.
3.  Người nữ nhận được các lời cầu hôn mới sẽ so sánh chúng với lời cầu hôn đã giữ lại trước đó, chỉ giữ lại một lời cầu hôn mà cô ấy thích nhất (có thể là chính bản thân cô ấy), và từ chối tất cả các lời cầu hôn khác. Đánh dấu lại các người nam bị từ chối thành đang hoạt động.
4.  Lặp lại hai bước trước đó cho đến khi không còn người nam nào đang hoạt động. Lúc này, các người nữ chấp nhận lời cầu hôn mà họ đang giữ lại. Kết quả cặp ghép thu được chính là một cặp ghép ổn định.

Do mỗi người nam cầu hôn mỗi người nữ tối đa một lần, thuật toán chắc chắn kết thúc trong thời gian $O(|M||W|)$.

Cài đặt tham khảo như sau:

??? example "Cài đặt tham khảo bài mẫu [SPOJ STABLEMP - Stable Marriage Problem](https://www.spoj.com/problems/STABLEMP/)"
    ```cpp
    --8<-- "docs/graph/code/graph-matching/stable-match/stable-match.cpp"
    ```

### Tính chất của cặp ghép ổn định

Cặp ghép ổn định có những tính chất lý thuyết rất đẹp. Trước hết, thuật toán Gale–Shapley đã chứng minh một cách kiến thiết rằng cặp ghép ổn định luôn tồn tại.

???+ note "Định lý 1 (Gale and Shapley, 1962)"
    Kết quả mà thuật toán Gale–Shapley thu được là một cặp ghép ổn định. Do đó, cặp ghép ổn định luôn tồn tại.

??? note "Chứng minh"
    Người nam sẽ không cầu hôn người nữ mà anh ta không chấp nhận, và người nữ cũng sẽ lập tức từ chối lời cầu hôn của người nam mà cô ấy không chấp nhận. Vì vậy, nam và nữ ghép đôi với nhau cuối cùng chắc chắn chấp nhận lẫn nhau, không thể tồn tại cá nhân cản trở. Để chứng minh nó là cặp ghép ổn định, chỉ cần chỉ ra không tồn tại cặp cản trở.
    
    Chứng minh phản chứng. Giả sử $(m,w)$ là một cặp cản trở. Khi đó, vì $\mu(m)\prec_m w$, người nam $m$ chắc chắn đã từng cầu hôn $w$. Tuy nhiên, vì người nữ $w$ đã từ chối $m$, cô ấy chắc chắn đã nhận được lời cầu hôn của một người $m'$ mà cô ấy thích hơn. Nếu $m'\neq \mu(w)$, thì người nữ $w$ chỉ có thể thích $\mu(w)$ hơn nữa so với $m'$. Từ đó suy ra, so với $m$, người nữ $w$ chắc chắn thích đối tượng ghép đôi cuối cùng $\mu(w)$ hơn. Điều này mâu thuẫn với việc $(m,w)$ là cặp cản trở. Vậy cặp ghép là ổn định.

???+ note "Hệ quả"
    Nếu $|M|=|W|$ và mọi người khác giới đều chấp nhận được, thì tồn tại một cặp ghép hoàn hảo ổn định.

Trong thuật toán Gale–Shapley, có thể để bên nam cầu hôn hoặc để bên nữ cầu hôn. Thông thường, cặp ghép ổn định thu được từ hai phiên bản này của thuật toán Gale–Shapley không giống nhau. Thực tế, cặp ghép ổn định thu được từ thuật toán Gale–Shapley bên nam cầu hôn là có lợi nhất cho nam giới trong số tất cả các cặp ghép ổn định; và ngược lại.

???+ note "Định lý 2 (Gale and Shapley, 1962)"
    Đặt $\mu_M$ và $\mu_W$ lần lượt là cặp ghép ổn định thu được từ thuật toán Gale–Shapley bên nam cầu hôn và bên nữ cầu hôn. Với bất kỳ cặp ghép ổn định $\mu$ nào, đều có $\mu(m)\preceq_m\mu_M(m)$ với mọi $m\in M$, và $\mu(w)\preceq_w\mu_W(w)$ với mọi $w\in W$.

??? note "Chứng minh"
    Theo tính đối xứng, chỉ cần chứng minh $\mu(m)\preceq_m\mu_M(m)$ với mọi $m\in M$. Để làm điều này, vẫn xét thuật toán Gale–Shapley bên nam cầu hôn, và ký hiệu $k(m,w)$ là vòng lặp mà thuật toán đang thực hiện khi người nữ $w$ từ chối lời cầu hôn của người nam $m$. Vòng lặp này được xác định tốt (well-defined) đối với mọi $(m,w)$ thỏa mãn $\mu_M(m)\prec_m w$.
    
    Giả sử $\mu_M$ không phải là có lợi nhất cho tất cả nam giới, nghĩa là tồn tại cặp ghép ổn định $\mu$ và người nam $m\in M$ sao cho $\mu_M(m)\prec_m\mu(m)$. Vì cặp ghép $\mu_M$ ổn định nên $m\preceq_m\mu_M(m)\prec_m\mu(m)$, do đó $\mu(m)$ là một người nữ, và chắc chắn $k(m,\mu(m))$ được xác định tốt. Vậy không mất tính tổng quát, giả sử $m$ chính là người có $k(m,\mu(m))$ nhỏ nhất trong số tất cả những người nam như vậy. Giả sử trong quá trình thuật toán, khi người nữ $w=\mu(m)$ từ chối người nam $m$, người mà cô ấy giữ lại lời cầu hôn là người nam $m'$, tức là $m=\mu(w)\prec_w m'$. Vì $\mu$ là cặp ghép ổn định nên $(m',w)$ không thể là cặp cản trở, lại có $\mu(m')\neq w$, do đó $w\prec_{m'}\mu(m')$. Vì trong quá trình thuật toán Gale–Shapley, người nữ $w$ chưa chắc giữ lại lời cầu hôn của $m'$ cho đến cuối cùng, nên $\mu_M(m')\preceq_{m'}w\prec_{m'}\mu(m')$. Lúc này, $k(m',\mu(m'))$ được xác định tốt. Hơn nữa, vì $w\prec_{m'}\mu(m')$, nên chỉ sau khi người nữ $\mu(m')$ từ chối lời cầu hôn của $m'$, mới có chuyện $w$ giữ lại lời cầu hôn của $m'$, nghĩa là $k(m',\mu(m')) < k(m,\mu(m))$. Điều này mâu thuẫn với cách chọn $m$. Vậy theo chứng minh phản chứng, $\mu_M$ là cặp ghép ổn định có lợi nhất cho tất cả nam giới.

Một thị trường ghép đôi có thể tồn tại số lượng cặp ghép ổn định theo cấp số mũ. Đặt $\mathcal S$ là tập hợp tất cả các cặp ghép ổn định. Trên tập hợp này, có thể định nghĩa hai thứ tự bộ phận (partial order):

-   $\mu_1\preceq_M\mu_2$, khi và chỉ khi $\mu_1(m)\preceq_m\mu_2(m)$ với mọi $m\in M$;
-   $\mu_1\preceq_W\mu_2$, khi và chỉ khi $\mu_1(w)\preceq_w\mu_2(w)$ với mọi $w\in W$.

Hai thứ tự bộ phận này lần lượt biểu thị kết quả cặp ghép tốt hơn đối với tất cả nam giới và đối với tất cả nữ giới. Nói chung, hai cặp ghép ổn định bất kỳ chưa chắc so sánh được với nhau. Tuy nhiên, hai cặp ghép ổn định bất kỳ đều cảm sinh ra một sự phân rã như minh họa trong hình vẽ, sao cho trong ba phần thu được từ phân rã, lần lượt thỏa mãn $\mu_1\preceq_M\mu_2$, $\mu_1=\mu_2$ và $\mu_2\preceq_M\mu_1$. Lưu ý rằng mặc dù không được vẽ trực tiếp ra, phần $\mu_1=\mu_2$ thực chất bao gồm cả trường hợp ghép đôi với chính mình (tức là chưa được ghép đôi).

![](./images/stable-match-decompose.svg)

Sự phân rã này dựa trên bổ đề sau đây:

???+ note "Bổ đề (Knuth, 1976)"
    Cho $\mu_1$ và $\mu_2$ là hai cặp ghép ổn định. Đặt $M(\mu_i)=\{m\in M : \mu_j(m)\prec_m\mu_i(m)\}$ và $W(\mu_i)=\{w\in W:\mu_j(w)\prec_w\mu_i(w)\}$ lần lượt là tập hợp những người nam và những người nữ thích kết quả ghép đôi trong $\mu_i$ hơn, trong đó $i,j=1,2$ và $i\neq j$. Khi đó, $\mu_1$ và $\mu_2$ đều là song ánh giữa $M(\mu_1)$ và $W(\mu_2)$, và cũng đều là song ánh giữa $M(\mu_2)$ và $W(\mu_1)$.

??? note "Chứng minh"
    Lấy $m\in M(\mu_1)$. Vì $m\preceq_m \mu_2(m)\prec_m\mu_1(m)$ nên $\mu_1(m)\in W$. Đặt $w=\mu_1(m)$. Vì $\mu_2(w)\neq m$, mà $\mu_2(w)\prec_w m$ lại suy ra $(m,w)$ là cặp cản trở của $\mu_2$, nên $\mu_1(w)=m\prec_w\mu_2(w)$. Điều này có nghĩa là $w\in W(\mu_2)$. Điều này chứng tỏ $\mu_1(M(\mu_1))\subseteq W(\mu_2)$. Bằng tính đối xứng, ta cũng thiết lập được $\mu_2(W(\mu_2))\subseteq M(\mu_1)$. Vì $\mu_1$ và $\mu_2$ đều là đơn ánh nên $|M(\mu_1)|=|W(\mu_2)|$ và cả hai ánh xạ này đều là toàn ánh. Điều này chứng tỏ $\mu_1$ và $\mu_2$ đều là song ánh giữa $M(\mu_1)$ và $W(\mu_2)$. Tương tự, chúng cũng đều là song ánh giữa $M(\mu_2)$ và $W(\mu_1)$.

Bổ đề này chỉ ra rằng hai tập hợp sắp thứ tự bộ phận $(\mathcal S,\preceq_M)$ và $(\mathcal S,\preceq_W)$ là [đối ngẫu](../../math/order-theory.md#đối-ngẫu) của nhau. Hơn nữa, dưới mỗi thứ tự bộ phận, tập hợp $\mathcal S$ đều tạo thành một [dàn](../../math/order-theory.md#tập-có-hướng-và-dàn) (lattice). Vì $\mathcal S$ hữu hạn, hai dàn này chắc chắn tồn tại phần tử lớn nhất và phần tử nhỏ nhất. Hai phần tử cực trị này lần lượt chính là các cặp ghép ổn định thu được từ hai phiên bản của thuật toán Gale–Shapley đã đề cập ở trên.

???+ note "Định lý 3 (Conway and Knuth, 1976)"
    Các tập sắp thứ tự bộ phận $(\mathcal S,\preceq_M)$ và $(\mathcal S,\preceq_W)$ là các dàn đối ngẫu lẫn nhau. Hơn nữa, $\mu_M$ và $\mu_W$ lần lượt là phần tử lớn nhất và phần tử nhỏ nhất của $(\mathcal S,\preceq_M)$, đồng thời cũng lần lượt là phần tử nhỏ nhất và phần tử lớn nhất của $(\mathcal S,\preceq_W)$.

??? note "Chứng minh"
    Theo bổ đề, dễ dàng chỉ ra hai tập sắp thứ tự bộ phận là đối ngẫu của nhau. Nếu $\mu_1\preceq_M\mu_2$, điều này có nghĩa $M(\mu_1)=\varnothing$; theo bổ đề, $W(\mu_2)=\varnothing$, tức là $\mu_2\preceq_W\mu_1$. Và ngược lại. Điều này chứng tỏ cả hai đối ngẫu lẫn nhau. Kết hợp thêm với Định lý 2 ở trên, ta thu được $\mu_M$ và $\mu_W$ là các phần tử cực trị của hai tập sắp thứ tự bộ phận. Điều cần chứng minh thêm trong mệnh đề là hai tập sắp thứ tự bộ phận là các dàn. Theo tính đối xứng, chỉ cần chứng minh $(\mathcal S,\preceq_M)$ là dàn. Lại theo tính đối xứng của phép giao và phép hợp, chỉ cần chứng minh hợp của các cặp ghép ổn định vẫn là cặp ghép ổn định. Một cách hình thức, với mọi $\mu_1,\mu_2\in\mathcal S$, cần chứng minh cặp ghép $\mu=\mu_1\lor_M\mu_2$ thỏa mãn $\mu(m)=\mu_1(m)\lor_m\mu_2(m)$ với mọi $m\in M$ là một cặp ghép ổn định, trong đó $\lor_m$ là phép hợp dưới thứ tự toàn phần $\preceq_m$ (tức là người mà $m$ thích hơn trong hai người).
    
    Vẫn sử dụng ký hiệu trong bổ đề. Với $i\in M(\mu_1)\cup W(\mu_2)$, đặt $\mu(i)=\mu_1(i)$; ngược lại, đặt $\mu(i)=\mu_2(i)$. Theo bổ đề, $\mu_1$ và $\mu_2$ đều ánh xạ tập hợp $M(\mu_1)\cup W(\mu_2)$ vào chính nó, do đó $\mu$ là một cặp ghép được xác định tốt. Vì $\mu_1$ và $\mu_2$ đều ổn định nên không tồn tại cá nhân cản trở, và $\mu$ cũng vậy. Giả sử $(m,w)$ là cặp cản trở của $\mu$. Nếu $m\in M(\mu_1)$, thì $\mu_2(m)\prec_m\mu_1(m)=\mu(m)\prec_m w$. Lúc này, nếu $w\in W(\mu_2)$, thì $\mu_1(w)=\mu(w)\prec_w m$, suy ra $(m,w)$ là cặp cản trở của $\mu_1$, mâu thuẫn; ngược lại, $w\in W\setminus W(\mu_2)$, ta có $\mu_2(w)=\mu(w)\prec_w m$, suy ra $(m,w)$ là cặp cản trở của $\mu_2$, cũng mâu thuẫn. Tương tự, trường hợp $m\in M\setminus M(\mu_1)$ cũng chỉ dẫn đến mâu thuẫn. Theo chứng minh phản chứng, cặp cản trở như vậy không tồn tại. Vậy $\mu_1\lor_M\mu_2$ là cặp ghép ổn định. Mệnh đề được chứng minh.

Cuối cùng, trong tất cả các cặp ghép ổn định, tập hợp những người nam và những người nữ chưa được ghép đôi đều cố định.

???+ note "Định lý 4 (McVitie and Wilson, 1970)"
    Cho $\mu_1$ và $\mu_2$ là hai cặp ghép ổn định. Khi đó, tập hợp điểm bất động của $\mu_1$ và $\mu_2$ là giống nhau.

??? note "Chứng minh"
    Giả sử tồn tại $m\in M$ sao cho $\mu_1(m)=m$ và $\mu_2(m)\neq m$ đối với một cặp $\mu_1,\mu_2\in\mathcal S$ nào đó. Lúc này, ta có $m\in M(\mu_2)$. Theo bổ đề suy ra $m=\mu_1(m)\in W(\mu_1)$, điều này mâu thuẫn với $m\in M$. Do đó, không tồn tại $m\in M$ như vậy. Tương tự, cũng không tồn tại $w\in W$ như vậy. Vì vậy, tập hợp điểm bất động của hai cặp ghép ổn định bất kỳ tất yếu phải giống nhau.

Ngoài các tính chất đã thảo luận trong phần này, cặp ghép ổn định còn có một số tính chất chiến lược (strategic properties) rất tốt. Về những nội dung này, có thể tham khảo các tài liệu được cung cấp ở cuối bài.

## Các bài toán liên quan

Cặp ghép ổn định và các bài toán tương tự còn xuất hiện trong nhiều tình huống khác.

### Bài toán tuyển sinh đại học

Nếu nới lỏng ràng buộc ghép đôi một-một trong bài toán hôn nhân ổn định, cho phép ghép đôi nhiều-một, ta thu được **bài toán tuyển sinh đại học** (college admissions problem). Lúc này, một trường đại học có thể tuyển nhiều sinh viên miễn là không vượt quá chỉ tiêu tuyển sinh; tuy nhiên, một sinh viên vẫn chỉ được phép vào học tại tối đa một trường. Các tình huống tương tự cũng xuất hiện trong tuyển dụng công ty, bệnh viện tuyển bác sĩ thực tập, v.v.

Đối với loại bài toán này, thuật toán Gale–Shapley vẫn áp dụng được. Ví dụ, trong thuật toán Gale–Shapley do sinh viên nộp đơn, trường đại học có thể duy trì một danh sách chờ (waitlist) có độ dài không vượt quá chỉ tiêu, mỗi lần chỉ cần số lượng đơn vượt quá chỉ tiêu thì từ chối đơn của sinh viên kém nhất là được. Các thảo luận ở trên về tính chất của cặp ghép ổn định vẫn áp dụng cho tình huống này. Đặc biệt, phiên bản tương ứng của Định lý 4 là: trong tất cả các cặp ghép ổn định, số lượng sinh viên mà mỗi trường tuyển được là cố định. Điều này còn được gọi là **định lý bệnh viện nông thôn** (rural hospitals theorem). Bởi vì nó có nghĩa là bất kể thay đổi cơ chế ghép đôi như thế nào, miễn là kết quả thu được ổn định, thì những bệnh viện nông thôn không tuyển đủ bác sĩ sẽ mãi mãi không tuyển đủ.

### Bài toán bạn cùng phòng ổn định

Nếu nới lỏng điều kiện chỉ được ghép đôi với người khác giới trong bài toán hôn nhân ổn định, ta thu được **bài toán bạn cùng phòng ổn định** (stable roommates problem). Lúc này, ban đầu chỉ có một số sinh viên, cần ghép đôi từng cặp hai người một để trở thành bạn cùng phòng. Đối với loại bài toán này, cặp ghép ổn định chưa chắc đã tồn tại. Irving vào năm 1985 đã đề xuất một thuật toán có thể giải quyết bài toán này trong thời gian $O(n^2)$.

### Bài toán thị trường nhà ở

Trong bài toán hôn nhân ổn định, hai nhóm cá nhân có sở thích lẫn nhau, nên đây là bài toán cặp ghép hai phía. Ngoài ra, cũng có thể xét bài toán cặp ghép một phía. Một tình huống phổ biến là **bài toán thị trường nhà ở** (housing market problem). Có $n$ cư dân, mỗi người sở hữu một căn nhà. Mỗi người có một thứ tự ưu tiên nghiêm ngặt đối với tất cả các căn nhà. Bây giờ, cần phân bổ lại các căn nhà này cho các cư dân, yêu cầu mỗi cư dân không thể được phân bổ căn nhà tệ hơn căn nhà ban đầu của mình, và không tồn tại bất kỳ nhóm cư dân nào có thể tự ý trao đổi nhà cho nhau để đạt được kết quả hài lòng hơn. Đối với bài toán này, có thể giải quyết trong thời gian $O(n^2)$ thông qua thuật toán Top Trading Cycle. Loại bài toán này cũng xuất hiện trong các tình huống như ghép thận, v.v.

## Bài tập

-   [UOJ 41.【清华集训 2014】矩阵变换](https://uoj.ac/problem/41)
-   [Codeforces 1147 F. Zigzag Game](https://codeforces.com/problemset/problem/1147/F)

## Tài liệu tham khảo và chú thích

-   [什么是算法：如何寻找稳定的婚姻搭配 - Matrix67](https://matrix67.com/blog/archives/2976)
-   [Gale–Shapley 算法：在二分图中寻找稳定匹配](https://reimuyk.github.io/2021-03-24-Gale-Shapley-Algorithm/)
-   [Stable matching problem - Wikipedia](https://en.wikipedia.org/wiki/Stable_matching_problem)
-   [Lattice of stable matchings - Wikipedia](https://en.wikipedia.org/wiki/Lattice_of_stable_matchings)
-   [Stable roommates problem - Wikipedia](https://en.wikipedia.org/wiki/Stable_roommates_problem)
-   [Top trading cycle - Wikipedia](https://en.wikipedia.org/wiki/Top_trading_cycle)
-   [Stable matching: Theory, evidence, and practical design - the 2012 Nobel Prize in Economics](https://www.nobelprize.org/uploads/2018/06/popular-economicsciences2012.pdf)
-   [Notes on Matching and Market Design by Xiang Sun](https://www.xiangsun.org/wp-content/uploads/2013/02/notes-2015-matching.pdf)
-   Gale, David, and Lloyd S. Shapley. "College admissions and the stability of marriage." The American Mathematical Monthly 69, no. 1 (1962): 9-15.
-   Irving, Robert W. "An efficient algorithm for the stable roommates problem." Journal of Algorithms 6, no. 4 (1985): 577-595.
-   Knuth, Donald Ervin. "Mariages stables et leurs relations avec d’autres problèmes combinatoires." Les Presses de l’Université de Montréal (1976).
-   McVitie, David G., and Leslie B. Wilson. "Stable marriage assignment for unequal sets." BIT Numerical Mathematics 10, no. 3 (1970): 295-309.
-   Roth, Alvin E., and Marilda Sotomayor. "Two-sided matching." Handbook of game theory with economic applications 1 (1992): 485-541.
-   Roth, Alvin E. "Deferred acceptance algorithms: History, theory, practice, and open questions." International Journal of Game Theory 36, no. 3-4 (2008): 537-569.
